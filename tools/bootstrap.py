#!/usr/bin/env python3
# Copyright 2026 George Raftopoulos
# Use of this source code is governed by a BSD-style license that can be
# found in the LICENSE file.

"""Set up everything needed to build kenochrome, without depot_tools.

Downloads only the parts of Chromium that kenochrome uses (pinned in
engine/manifest.json), plus the pinned build tools (clang, rust, gn, siso,
python, node), around this repository, the same layout Chromium uses:

  kenochrome/              the engine folder (any name)
    src/                   the Chromium subset
      kenochrome/          this repository

Re-running is safe: finished steps are skipped. Normally started through
bootstrap.ps1 (Windows) or bootstrap.sh (Linux), which provide Python.

Needs: git, and on Windows Visual Studio 2026 with the C++ workload and the
Windows SDK listed in README.md.
"""

import argparse
import concurrent.futures
import hashlib
import json
import os
import platform
import shutil
import subprocess
import sys
import tarfile
import tempfile
import time
import urllib.request
import zipfile

REPO_ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ENGINE_META = os.path.join(REPO_ROOT, "engine")
IS_WIN = os.name == "nt"
GCS_BASE = "https://storage.googleapis.com/"
CIPD_BACKEND = "https://chrome-infra-packages.appspot.com"


def log(msg):
    print(msg, flush=True)


def fail(msg):
    print(f"\nERROR: {msg}", file=sys.stderr, flush=True)
    sys.exit(1)


def git(args, cwd, check=True, quiet=False):
    cmd = ["git", "-c", "core.longpaths=true", "-c", "advice.detachedHead=false",
           # Only used with --mirror (local repos); remote servers ignore them.
           "-c", "uploadpack.allowFilter=true", "-c", "uploadpack.allowAnySHA1InWant=true"]
    res = subprocess.run(cmd + args, cwd=cwd, capture_output=True, text=True)
    if check and res.returncode != 0:
        raise RuntimeError(f"git {' '.join(args[:3])} in {cwd} failed:\n{res.stderr.strip()}")
    return res.stdout.strip()


def engine_dir():
    """The repository must sit at <engine>/src/kenochrome."""
    parent = os.path.dirname(REPO_ROOT)
    if os.path.basename(parent) != "src" or os.path.basename(REPO_ROOT) != "kenochrome":
        fail("this repository must be cloned into a folder named src/kenochrome, e.g.\n"
             "  git clone https://github.com/raytopoulos/kenochrome kenochrome/src/kenochrome\n"
             f"It is at {REPO_ROOT}")
    engine = os.path.dirname(parent)
    if os.path.exists(os.path.join(engine, ".gclient")):
        fail(f"{engine} is a full Chromium checkout made with gclient. Build there with\n"
             "autoninja instead; bootstrap would reduce it to kenochrome's subset.")
    return engine


def platform_name():
    if IS_WIN:
        return "windows-amd64"
    machine = platform.machine().lower()
    return "linux-arm64" if machine in ("aarch64", "arm64") else "linux-amd64"


# ---------------------------------------------------------------------------
# Downloads

def download(url, dest, sha256=None, sha1=None, label=None):
    """Downloads url to dest, verifying a hash. Retries a few times."""
    label = label or os.path.basename(dest)
    tmp = dest + ".part"
    for attempt in range(4):
        try:
            h256, h1 = hashlib.sha256(), hashlib.sha1()
            with urllib.request.urlopen(url, timeout=60) as resp, open(tmp, "wb") as out:
                total = int(resp.headers.get("Content-Length") or 0)
                done, last = 0, 0.0
                while True:
                    chunk = resp.read(1 << 20)
                    if not chunk:
                        break
                    out.write(chunk)
                    h256.update(chunk)
                    h1.update(chunk)
                    done += len(chunk)
                    if total > 50 << 20 and time.time() - last > 5:
                        last = time.time()
                        log(f"    {label}: {done >> 20}/{total >> 20} MiB")
            if sha256 and h256.hexdigest() != sha256:
                raise RuntimeError(f"sha256 mismatch for {url}")
            if sha1 and h1.hexdigest() != sha1:
                raise RuntimeError(f"sha1 mismatch for {url}")
            os.replace(tmp, dest)
            return
        except Exception as e:  # pylint: disable=broad-except
            if attempt == 3:
                fail(f"could not download {url}: {e}")
            log(f"    retrying {label} ({e})")
            time.sleep(3 * (attempt + 1))


# ---------------------------------------------------------------------------
# Steps

def fetch_git(engine, entry, mirror):
    path = os.path.join(engine, *entry["path"].split("/"))
    url = entry["url"]
    if mirror:
        url = os.path.join(mirror, *entry["path"].split("/"))
    rev = entry["revision"]
    os.makedirs(path, exist_ok=True)
    if not os.path.isdir(os.path.join(path, ".git")):
        git(["init", "-q"], path)
        git(["config", "core.autocrlf", "false"], path)
        git(["config", "core.longpaths", "true"], path)
        git(["remote", "add", "origin", url], path)
    else:
        git(["remote", "set-url", "origin", url], path)

    cone = "\n".join(entry["cone"]) + "\n"
    want = os.path.join(path, ".git", "keno_cone")
    same_cone = os.path.exists(want) and open(want, encoding="utf-8").read() == cone
    head = git(["rev-parse", "-q", "--verify", "HEAD"], path, check=False)
    if head == rev and same_cone:
        return f"  {entry['path']}: up to date"

    # Choose the files before fetching, so only their contents are downloaded.
    res = subprocess.run(["git", "sparse-checkout", "set", "--cone", "--stdin"],
                         cwd=path, input=cone, capture_output=True, text=True)
    if res.returncode != 0:
        raise RuntimeError(f"sparse-checkout in {path} failed:\n{res.stderr}")
    if head != rev:
        git(["fetch", "-q", "--depth=1", "--filter=blob:none", "origin", rev], path)
        git(["checkout", "-q", "--detach", rev], path)
    with open(want, "w", encoding="utf-8") as f:
        f.write(cone)
    return f"  {entry['path']}: {entry['files']} files @ {rev[:10]}"


def step_git(engine, manifest, mirror, jobs):
    entries = manifest["git"]
    log(f"[1/7] Fetching {len(entries)} git repos (only the needed files)...")
    # The main repo first: the others live inside its folder.
    first = [e for e in entries if e["path"] == "src"]
    rest = [e for e in entries if e["path"] != "src"]
    for e in first:
        log(fetch_git(engine, e, mirror))
    errors = []
    with concurrent.futures.ThreadPoolExecutor(jobs) as pool:
        futs = {pool.submit(fetch_git, engine, e, mirror): e for e in rest}
        for fut in concurrent.futures.as_completed(futs):
            try:
                log(fut.result())
            except Exception as e:  # pylint: disable=broad-except
                errors.append(str(e))
    if errors:
        fail("some repos failed:\n" + "\n".join(errors))


def cipd_client(engine):
    pins = json.load(open(os.path.join(ENGINE_META, "tools.json"), encoding="utf-8"))
    plat = platform_name()
    exe = os.path.join(engine, ".tools", "cipd.exe" if IS_WIN else "cipd")
    stamp = exe + ".version"
    version = pins["cipd_client_version"]
    if os.path.exists(exe) and os.path.exists(stamp) and open(stamp).read() == version:
        return exe
    os.makedirs(os.path.dirname(exe), exist_ok=True)
    digest = pins["cipd_client_sha256"].get(plat)
    if not digest:
        fail(f"no pinned CIPD client for {plat}")
    log("  downloading the CIPD client")
    download(f"{CIPD_BACKEND}/client?platform={plat}&version={version}", exe, sha256=digest)
    if not IS_WIN:
        os.chmod(exe, 0o755)
    with open(stamp, "w") as f:
        f.write(version)
    return exe


def step_cipd(engine, manifest, mirror):
    log(f"[2/7] Installing {len(manifest['cipd'])} CIPD tool packages...")
    if mirror:
        for item in manifest["cipd"]:
            copy_tree(os.path.join(mirror, *item["path"].split("/")),
                      os.path.join(engine, *item["path"].split("/")))
        return
    lines = ["$ParanoidMode CheckPresence", ""]
    by_path = {}
    for item in manifest["cipd"]:
        by_path.setdefault(item["path"], []).append(item)
    for path, items in sorted(by_path.items()):
        lines.append(f"@Subdir {path}")
        for it in items:
            lines.append(f"{it['package']} {it['version']}")
        lines.append("")
    ensure = os.path.join(engine, ".tools", "keno.ensure")
    with open(ensure, "w", encoding="utf-8", newline="\n") as f:
        f.write("\n".join(lines))
    res = subprocess.run([cipd_client(engine), "ensure", "-root", engine,
                          "-ensure-file", ensure, "-log-level", "warning"])
    if res.returncode != 0:
        fail("cipd ensure failed")


def step_gcs(engine, manifest, mirror):
    objs = manifest["gcs"]
    log(f"[3/7] Downloading {len(objs)} toolchain archives (clang, rust, node...)...")
    by_path = {}
    for o in objs:
        by_path.setdefault(o["path"], []).append(o)
    for path, items in sorted(by_path.items()):
        dest = os.path.join(engine, *path.split("/"))
        stamp_name = ".keno_gcs_" + hashlib.sha256(
            "".join(o["sha256"] for o in items).encode()).hexdigest()[:16]
        if os.path.exists(os.path.join(dest, stamp_name)):
            log(f"  {path}: up to date")
            continue
        if mirror:
            copy_tree(os.path.join(mirror, *path.split("/")), dest)
        else:
            if os.path.isdir(dest):
                shutil.rmtree(dest)
            os.makedirs(dest)
            for o in items:
                size = o["size"] >> 20
                log(f"  {path}: {o['object']} ({size} MiB)")
                url = GCS_BASE + o["bucket"] + "/" + o["object"]
                # Like gclient: archives are unpacked into the folder (even
                # when they have a file name), anything else is kept as is.
                name = o.get("output_file") or os.path.basename(o["object"])
                with tempfile.TemporaryDirectory(dir=engine) as tmp:
                    fetched = os.path.join(tmp, name)
                    download(url, fetched, sha256=o["sha256"], label=name)
                    if tarfile.is_tarfile(fetched):
                        with tarfile.open(fetched) as tar:
                            tar.extractall(dest, filter="tar")
                    elif zipfile.is_zipfile(fetched):
                        with zipfile.ZipFile(fetched) as z:
                            z.extractall(dest)
                    else:
                        shutil.move(fetched, os.path.join(dest, name))
        with open(os.path.join(dest, stamp_name), "w") as f:
            f.write("\n".join(o["object"] for o in items))


def step_sha1(engine, manifest, mirror):
    items = manifest["sha1_downloads"]
    log(f"[4/7] Downloading {len(items)} single tool files...")
    for it in items:
        dest = os.path.join(engine, *it["path"].split("/"))
        if os.path.exists(dest):
            with open(dest, "rb") as f:
                if hashlib.sha1(f.read()).hexdigest() == it["sha1"]:
                    continue
        if mirror:
            shutil.copyfile(os.path.join(mirror, *it["path"].split("/")), dest)
            continue
        download(GCS_BASE + it["bucket"] + "/" + it["sha1"], dest, sha1=it["sha1"])
        if not IS_WIN:
            os.chmod(dest, 0o755)


def step_generated(engine, manifest):
    log(f"[5/7] Placing {len(manifest['generated'])} pre-generated files...")
    for rel in manifest["generated"]:
        src = os.path.join(ENGINE_META, "generated", *rel.split("/"))
        dst = os.path.join(engine, *rel.split("/"))
        os.makedirs(os.path.dirname(dst), exist_ok=True)
        shutil.copyfile(src, dst)


def step_patches(engine, manifest):
    log(f"[6/7] Applying {len(manifest['patches'])} kenochrome patches to Chromium...")

    def git_apply(repo, patch, *flags):
        return subprocess.run(["git", "apply", *flags, patch], cwd=repo,
                              capture_output=True, text=True)

    # A copy of each applied patch is kept in the repo's .git/keno_patches, so
    # a changed or dropped patch can be reversed before the new one goes in.
    wanted = {}
    for p in manifest["patches"]:
        wanted.setdefault(p["repo"], {})[p["file"]] = p
    for g in manifest["git"]:
        repo = os.path.join(engine, *g["path"].split("/"))
        record_dir = os.path.join(repo, ".git", "keno_patches")
        if not os.path.isdir(record_dir):
            continue
        for name in os.listdir(record_dir):
            old = os.path.join(record_dir, name)
            new = os.path.join(ENGINE_META, "patches", name)
            if (name in wanted.get(g["path"], {}) and os.path.isfile(new)
                    and open(old, "rb").read() == open(new, "rb").read()):
                continue  # unchanged
            res = git_apply(repo, old, "--reverse")
            if res.returncode != 0:
                fail(f"cannot take out the old version of {name}:\n{res.stderr}")
            os.remove(old)
            log(f"  {name}: old version taken out")

    for p in manifest["patches"]:
        repo = os.path.join(engine, *p["repo"].split("/"))
        patch = os.path.join(ENGINE_META, "patches", p["file"])
        record = os.path.join(repo, ".git", "keno_patches", p["file"])
        os.makedirs(os.path.dirname(record), exist_ok=True)
        if git_apply(repo, patch, "--check", "--reverse").returncode == 0:
            shutil.copyfile(patch, record)
            log(f"  {p['file']}: already applied")
            continue
        res = git_apply(repo, patch)
        if res.returncode != 0:
            fail(f"patch {p['file']} does not apply:\n{res.stderr}\n"
                 f"If you changed these Chromium files yourself, restore them with "
                 f"`git checkout -- <file>` in {repo} and run bootstrap again.")
        shutil.copyfile(patch, record)
        log(f"  {p['file']}: applied")


def step_configure(engine, out_dir):
    log("[7/7] Configuring the build...")
    src = os.path.join(engine, "src")
    out = os.path.join(src, *out_dir.split("/"))
    os.makedirs(out, exist_ok=True)
    args = os.path.join(out, "args.gn")
    if not os.path.exists(args):
        shutil.copyfile(os.path.join(ENGINE_META, "args.gn"), args)
    sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
    import build  # pylint: disable=import-outside-toplevel
    build.run_gn(engine, out_dir)


def copy_tree(src, dst):
    if not os.path.exists(src):
        fail(f"mirror is missing {src}")
    if os.path.isdir(dst):
        shutil.rmtree(dst)
    shutil.copytree(src, dst, symlinks=False)


def main():
    ap = argparse.ArgumentParser(description=__doc__,
                                 formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--out-dir", default="out/Default")
    ap.add_argument("--jobs", type=int, default=6, help="parallel git fetches")
    ap.add_argument("--mirror", help="copy from a local full Chromium checkout "
                    "(its gclient root) instead of the network; for testing")
    ap.add_argument("--skip-configure", action="store_true")
    opts = ap.parse_args()

    manifest = json.load(open(os.path.join(ENGINE_META, "manifest.json"), encoding="utf-8"))
    if manifest["platform"] != ("win" if IS_WIN else "linux"):
        fail(f"engine/manifest.json is for {manifest['platform']}; "
             "run tools/export_manifest.py on this platform first")
    engine = engine_dir()
    mirror = os.path.abspath(opts.mirror) if opts.mirror else None

    log(f"kenochrome engine (Chromium {manifest['chromium_version']}) -> {engine}")
    t0 = time.time()
    step_git(engine, manifest, mirror, opts.jobs)
    step_cipd(engine, manifest, mirror)
    step_gcs(engine, manifest, mirror)
    step_sha1(engine, manifest, mirror)
    step_generated(engine, manifest)
    step_patches(engine, manifest)
    if not opts.skip_configure:
        step_configure(engine, opts.out_dir)
    build_cmd = ".\\build.ps1" if IS_WIN else "./build.sh"
    log(f"\nDone in {int(time.time() - t0)} s. Build with:\n  {build_cmd}")


if __name__ == "__main__":
    main()
