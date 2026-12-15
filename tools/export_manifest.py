#!/usr/bin/env python3
# Copyright 2026 George Raftopoulos
# Use of this source code is governed by a BSD-style license that can be
# found in the LICENSE file.

"""Maintainer tool: record exactly which parts of Chromium kenochrome needs.

Run this in a full Chromium checkout (made with gclient) after kenochrome has
been built there. It writes, into this repository:

  engine/manifest.json  pinned git repos (with the directories to check out),
                        CIPD packages and Google Storage downloads
  engine/generated/     small files that gclient hooks normally generate
  engine/patches/       local changes to Chromium files, as git diffs

tools/bootstrap.py then reproduces the needed subset on any machine, without
depot_tools and without downloading all of Chromium.

Example:
  python3 tools/export_manifest.py --checkout <gclient root> --out-dir out/Default
"""

import argparse
import collections
import json
import os
import posixpath
import re
import shutil
import subprocess
import sys
import tempfile

REPO_ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ENGINE_DIR = os.path.join(REPO_ROOT, "engine")

# The pinned Chromium source comes from upstream, not from a personal fork.
UPSTREAM_SRC_URL = "https://chromium.googlesource.com/chromium/src.git"

# Needed even though no build step lists them as inputs: tools run by the
# build and configuration read by gn/siso at startup.
ALWAYS_DIRS = [
    "build/config/siso",
    "third_party/siso/cipd",
    "buildtools/win",
    "buildtools/linux64",
    "third_party/cpython3/host",
    "third_party/llvm-build/Release+Asserts",
    "third_party/rust-toolchain",
    # Checked with path_exists(), which gn does not record as a dependency.
    "build/modules/win",
    "build/modules/linux-x64",
    # Checked-in midl.exe/mc.exe outputs that midl.py and message_compiler.py
    # copy and compare against without declaring them.
    "third_party/win_build_output",
    "third_party/dawn/third_party/directx-shader-compiler/win_build_output",
    # Go toolchain that dawn's generate-sources-gn.py runs.
    "third_party/dawn/tools/golang/windows-amd64",
    "third_party/dawn/tools/golang/linux-amd64",
]

# Go programs build steps run with "go run": (module dir, package). The
# exporter keeps the module files and every package `go list -deps` reports.
# build.py sets GOPROXY=off, so they must only need the standard library.
GO_PACKAGES = [
    ("third_party/dawn", "./tools/src/cmd/gen/sources"),
]

# Python scripts that import modules their .pydeps do not list. The exporter
# runs each one under an audit hook (tools/pytrace.py) and keeps every file it
# opens. "{tmp}" is replaced by a scratch output directory.
TRACED_SCRIPTS = [
    ("third_party/catapult/tracing/bin/generate_about_tracing_contents",
     ["--outdir", "{tmp}"]),
    ("third_party/dawn/tools/generate-sources-gn.py", ["{tmp}"]),
]

# Tools that build steps run (so not recorded as inputs) and that come from
# sync hooks rather than DEPS.
ALWAYS_FILES = [
    "build/toolchain/win/rc/win/rc.exe",
    # siso's config loads this; the configure_siso hook writes it.
    "build/config/siso/backend_config/backend.star",
    # gn sets up the build for siso only if this exists (build/toolchain/siso.gni).
    "build/config/siso/.sisoenv",
    "build/util/LASTCHANGE",
    "build/util/LASTCHANGE.committime",
]

# The kenochrome checkout itself is linked into src/, never exported.
SELF_DIR = "kenochrome"


def log(msg):
    print(msg, flush=True)


def run(cmd, cwd=None, **kw):
    return subprocess.run(cmd, cwd=cwd, check=True, capture_output=True,
                          **kw).stdout


def to_posix(p):
    return p.replace("\\", "/")


# ---------------------------------------------------------------------------
# What does the build read?

def step_outputs(siso, src, out_dir):
    """Maps every output in the build graph to all outputs of its step."""
    log("Reading the build graph...")
    proc = subprocess.Popen([siso, "query", "graph", "-C", out_dir], cwd=src,
                            stdout=subprocess.PIPE, stderr=subprocess.DEVNULL)
    siblings = {}
    for raw in proc.stdout:
        if b'"extra_outputs"' not in raw:
            continue
        step = json.loads(raw)
        outs = [step["output"]] + step["extra_outputs"]
        for o in outs:
            siblings[o] = outs
    proc.wait()
    return siblings


def siso_needed_files(src, out_dir, target):
    """Source files (relative to src) read while building |target|."""
    siso = os.path.join(src, "third_party", "siso", "cipd",
                        "siso.exe" if os.name == "nt" else "siso")
    log(f"Asking siso for the inputs of {target}...")
    inputs = run([siso, "query", "inputs", "-C", out_dir, target],
                 cwd=src).decode("utf-8").split()
    generated = {p for p in inputs if not p.startswith("../../")}
    generated.add(target)
    # A step's deps are recorded under its first output, which may be a stamp
    # nothing consumes (grit's .d.stamp), so take every output of each step.
    siblings = step_outputs(siso, src, out_dir)
    for g in list(generated):
        generated.update(siblings.get(g, ()))
    needed = set()

    def add(p):
        # Include paths often look like "a/b/../c.h": normalize them.
        p = posixpath.normpath(to_posix(p))
        if p.startswith("../../"):
            needed.add(p[6:])

    for p in inputs:
        add(p)

    log("Reading headers recorded in the deps log...")
    proc = subprocess.Popen([siso, "query", "deps", "-C", out_dir], cwd=src,
                            stdout=subprocess.PIPE, stderr=subprocess.DEVNULL)
    take = False
    for raw in proc.stdout:
        line = raw.decode("utf-8", "replace")
        if not line.startswith(" "):
            take = line.split(": #", 1)[0].strip() in generated
        elif take:
            add(line.strip())
    proc.wait()

    # Actions with a depfile but no "deps =" line (grit, for one) keep their
    # .d files in the build dir instead of the deps log.
    log("Reading depfiles in the build dir...")
    out_abs = os.path.join(src, out_dir)
    for root, _, files in os.walk(out_abs):
        for name in files:
            if not name.endswith(".d"):
                continue
            path = os.path.join(root, name)
            try:
                text = open(path, encoding="utf-8", errors="replace").read()
            except OSError:
                continue
            text = text.replace("\\\r\n", " ").replace("\\\n", " ")
            for rule in text.splitlines():
                head, sep, deps = rule.partition(": ")
                if not sep:
                    continue
                if any(posixpath.normpath(to_posix(t)) in generated
                       for t in head.split()):
                    for d in deps.split():
                        add(d)
    return needed


PROTO_IMPORT = re.compile(r'^\s*import\s+(?:public\s+|weak\s+)?"([^"]+)"', re.M)


def proto_imports(src, needed):
    """.proto files imported by needed .proto files (protoc writes no depfile)."""
    todo = [p for p in needed if p.endswith(".proto")]
    found = set()
    while todo:
        f = todo.pop()
        try:
            text = open(os.path.join(src, f), encoding="utf-8").read()
        except OSError:
            continue
        for imp in PROTO_IMPORT.findall(text):
            # protoc's -I roots are always ancestors of the importing file.
            d = posixpath.dirname(f)
            while True:
                cand = posixpath.normpath(posixpath.join(d, imp))
                if os.path.isfile(os.path.join(src, cand)):
                    if cand not in needed and cand not in found:
                        found.add(cand)
                        todo.append(cand)
                    break
                if not d:
                    break
                d = posixpath.dirname(d)
    return found


def traced_files(src):
    """Files opened by TRACED_SCRIPTS, run in the full checkout."""
    py = os.path.join(src, "third_party", "cpython3", "host", "bin",
                      "python3.exe" if os.name == "nt" else "python3")
    tracer = os.path.join(os.path.dirname(os.path.abspath(__file__)), "pytrace.py")
    found = set()
    for script, args in TRACED_SCRIPTS:
        tmp = tempfile.mkdtemp(prefix="keno_trace_")
        log_file = os.path.join(tmp, "trace.txt")
        os.makedirs(os.path.join(tmp, "out"))
        try:
            log(f"Tracing {script}...")
            run([py, "-ES", tracer, log_file, os.path.join(src, script)] +
                [a.replace("{tmp}", os.path.join(tmp, "out")) for a in args],
                cwd=src)
            for line in open(log_file, encoding="utf-8").read().splitlines():
                if line.endswith(os.sep):
                    continue  # a directory listing; the files read are recorded
                try:
                    rel = os.path.relpath(line, src)
                except ValueError:
                    continue  # another drive
                if rel.startswith("..") or rel.startswith("out" + os.sep):
                    continue
                rel = to_posix(rel)
                if "__pycache__" not in rel and os.path.isfile(os.path.join(src, rel)):
                    found.add(rel)
        finally:
            shutil.rmtree(tmp, ignore_errors=True)
    return found


LICENSE_NAME = re.compile(
    r"^(README\.chromium|(UN)?LICEN[CS]E.*|COPYING.*|NOTICE.*|PATENTS.*)$", re.I)


def license_files(src, needed):
    """README.chromium and license files of every project the build uses.

    The build never reads them, but anyone shipping a binary must pass the
    licenses on (tools/licenses/licenses.py collects them for a credits page).
    Looks in every directory above a needed file, and follows the "License
    File:" entries of each README.chromium found.
    """
    dirs = set()
    for p in needed:
        d = p.rstrip("/") if p.endswith("/") else posixpath.dirname(p)
        while d and d not in dirs:
            dirs.add(d)
            d = posixpath.dirname(d)
    dirs.add("")
    found = set()
    for d in dirs:
        try:
            names = os.listdir(os.path.join(src, d))
        except OSError:
            continue
        for name in names:
            rel = posixpath.join(d, name) if d else name
            if LICENSE_NAME.match(name) and os.path.isfile(os.path.join(src, rel)):
                found.add(rel)
        if "README.chromium" not in names:
            continue
        readme = os.path.join(src, d, "README.chromium")
        for line in open(readme, encoding="utf-8", errors="replace"):
            m = re.match(r"License File:\s*(.+)", line)
            if not m:
                continue
            for f in m.group(1).split(","):
                f = f.strip()
                if not f:
                    continue
                rel = f[2:] if f.startswith("//") else posixpath.join(d, f)
                rel = posixpath.normpath(rel)
                if os.path.isfile(os.path.join(src, rel)):
                    found.add(rel)
    return found - needed


def go_files(src):
    """Module files and package dirs of GO_PACKAGES."""
    found = set()
    plat = "windows-amd64" if os.name == "nt" else "linux-amd64"
    for module, pkg in GO_PACKAGES:
        mod_dir = os.path.join(src, module)
        go = os.path.join(mod_dir, "tools", "golang", plat, "bin",
                          "go.exe" if os.name == "nt" else "go")
        env = dict(os.environ, GOPROXY="off", GO111MODULE="on", CGO_ENABLED="0",
                   GOTOOLCHAIN="local")
        log(f"Listing Go packages of {module}/{pkg}...")
        out = run([go, "list", "-deps", "-f", "{{if not .Standard}}{{.Dir}}{{end}}", pkg],
                  cwd=mod_dir, env=env).decode("utf-8")
        for d in out.split():
            rel = to_posix(os.path.relpath(d, src))
            if not rel.startswith(".."):
                found.add(rel + "/")
        for f in ("go.mod", "go.sum"):
            if os.path.isfile(os.path.join(mod_dir, f)):
                found.add(f"{module}/{f}")
    return found


def gn_build_files(src, out_dir, target_label):
    """BUILD.gn/.gni files gn loads when rooted at |target_label|."""
    log("Running gn with only kenochrome as root, to list build files...")
    args_gn = open(os.path.join(src, out_dir, "args.gn"), encoding="utf-8").read()
    args = "\n".join(l for l in args_gn.splitlines()
                     if not l.strip().startswith("root_extra_deps"))
    probe = tempfile.mkdtemp(prefix="keno_probe_", dir=os.path.join(src, "out"))
    try:
        with open(os.path.join(probe, "args.gn"), "w", encoding="utf-8") as f:
            f.write(args + "\n")
        gn = os.path.join(src, "buildtools", "win" if os.name == "nt" else "linux64",
                          "gn.exe" if os.name == "nt" else "gn")
        run([gn, "gen", probe, f"--root-target={target_label}"], cwd=src)
        deps = open(os.path.join(probe, "build.ninja.d"), encoding="utf-8").read()
    finally:
        shutil.rmtree(probe, ignore_errors=True)
    files = set()
    for tok in deps.split():
        tok = to_posix(tok)
        if tok.startswith("../../"):
            files.add(posixpath.normpath(tok[6:]))
    return files | gn_probed_paths(src, files)


def gn_probed_paths(src, gn_files):
    """Paths gn looks at through path_exists()/expand_directory().

    gn does not record these in build.ninja.d, so they are found by scanning
    the loaded gn files for literal arguments.
    """
    pattern = re.compile(r'\b(?:path_exists|expand_directory)\(\s*"([^"$]+)"')
    found = set()
    for f in gn_files:
        try:
            text = open(os.path.join(src, f), encoding="utf-8").read()
        except OSError:
            continue
        for arg in pattern.findall(text):
            rel = arg[2:] if arg.startswith("//") else posixpath.join(posixpath.dirname(f), arg)
            rel = posixpath.normpath(rel)
            full = os.path.join(src, rel)
            if os.path.isdir(full):
                found.add(rel + "/")
            elif os.path.isfile(full):
                found.add(rel)
    return found


# ---------------------------------------------------------------------------
# Where does each file come from?

def load_gclient_entries(checkout):
    scope = {}
    exec(open(os.path.join(checkout, ".gclient_entries"), encoding="utf-8").read(), scope)
    return scope["entries"]


def builtin_vars(platform):
    is_win = platform == "win"
    names = ["android", "chromeos", "fuchsia", "ios", "mac", "arm", "arm64",
             "x86", "mips", "mips64", "ppc", "riscv64", "s390", "loong64"]
    v = {f"checkout_{n}": False for n in names}
    v.update({
        "checkout_win": is_win,
        "checkout_linux": not is_win,
        "checkout_x64": True,
        "host_os": "win" if is_win else "linux",
        "host_cpu": "x64",
    })
    return v


class DepsReader:
    """Evaluates DEPS files with depot_tools' own parser."""

    def __init__(self, depot_tools, checkout, platform):
        sys.path.insert(0, depot_tools)
        import gclient_eval  # pylint: disable=import-outside-toplevel
        self.ge = gclient_eval
        self.checkout = checkout
        self.platform = platform
        self.deps = {}   # path -> (dep dict, vars)
        self.hooks = []  # (hook dict, vars)
        self._read("src", {})

    def _read(self, repo_path, parent_vars):
        deps_file = os.path.join(self.checkout, repo_path, "DEPS")
        if not os.path.exists(deps_file):
            return
        content = open(deps_file, encoding="utf-8").read()
        local = self.ge.Parse(content, deps_file,
                              builtin_vars=builtin_vars(self.platform))
        vars_ = dict(local.get("vars", {}))
        vars_.update(parent_vars)
        vars_.update(builtin_vars(self.platform))
        use_relative = local.get("use_relative_paths", False)
        for path, dep in local.get("deps", {}).items():
            full = posixpath.join(repo_path, path) if use_relative else path
            self.deps[full] = (dep, vars_)
        for hook in local.get("hooks", []):
            self.hooks.append((hook, vars_))
        for sub in local.get("recursedeps", []):
            sub_path = posixpath.join(repo_path, sub) if use_relative else sub
            if sub_path != repo_path and os.path.isdir(os.path.join(self.checkout, sub_path)):
                self._read(sub_path, {k: v for k, v in vars_.items()})

    def active(self, cond, vars_):
        if not cond:
            return True
        return self.ge.EvaluateCondition(cond, vars_)

    @staticmethod
    def fmt(s, vars_):
        class Keep(dict):
            def __missing__(self, k):
                return "{" + k + "}"
        return s.format_map(Keep({k: v for k, v in vars_.items()}))


def tracked_files(repo_dir):
    out = run(["git", "-C", repo_dir, "ls-files", "-z"])
    return {p for p in out.decode("utf-8", "replace").split("\0") if p}


def cone_dirs(rel_files):
    """Smallest set of directories for git's sparse cone mode.

    Cone mode includes every file under a listed directory, plus the files
    directly inside each of its parent directories. Listing only the deepest
    needed directories therefore still brings the files of the ones above.
    """
    dirs = {posixpath.dirname(p) for p in rel_files}
    parents = set()
    for d in dirs:
        while d:
            d = posixpath.dirname(d)
            parents.add(d)
    return sorted(d for d in dirs if d and d not in parents)


# ---------------------------------------------------------------------------

def main():
    ap = argparse.ArgumentParser(description=__doc__,
                                 formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--checkout", required=True,
                    help="gclient root (the folder that contains .gclient and src)")
    ap.add_argument("--out-dir", default="out/Default",
                    help="build dir inside src where kenochrome was built")
    ap.add_argument("--target", default="kenochrome")
    ap.add_argument("--depot-tools", default=os.environ.get("DEPOT_TOOLS", r"C:\src\depot_tools"))
    ap.add_argument("--platform", default="win" if os.name == "nt" else "linux")
    opts = ap.parse_args()

    checkout = os.path.abspath(opts.checkout)
    src = os.path.join(checkout, "src")

    needed = siso_needed_files(src, opts.out_dir, opts.target)
    needed |= gn_build_files(src, opts.out_dir, f"//{SELF_DIR}")
    needed |= traced_files(src)
    needed |= go_files(src)
    needed |= proto_imports(src, needed)
    licenses = license_files(src, needed)
    log(f"{len(licenses)} license and README.chromium files added")
    needed |= licenses
    needed = {"src/" + p for p in needed
              if p != SELF_DIR and not p.startswith(SELF_DIR + "/")}
    log(f"{len(needed)} files needed")

    entries = load_gclient_entries(checkout)
    git_deps, cipd_paths, gcs_paths = {}, set(), set()
    for key, url in entries.items():
        if url is None:
            continue
        path = key.split(":", 1)[0]
        if url.startswith("https://chrome-infra-packages.appspot.com/"):
            cipd_paths.add(path)
        elif url.startswith("gs://"):
            gcs_paths.add(path)
        elif ":" not in key:
            git_deps[path] = url

    reader = DepsReader(opts.depot_tools, checkout, opts.platform)

    def under(p, roots):
        best = None
        for r in roots:
            if (p == r or p.startswith(r + "/")) and (best is None or len(r) > len(best)):
                best = r
        return best

    for d in ALWAYS_DIRS:
        p = "src/" + d
        if not os.path.isdir(os.path.join(checkout, p)):
            continue
        if p in cipd_paths or p in gcs_paths:
            needed.add(p + "/.keep")  # marks the dep as needed
        else:
            needed.add(p + "/")

    for f in ALWAYS_FILES:
        if os.path.isfile(os.path.join(src, f)):
            needed.add("src/" + f)

    # Group needed files by where they come from.
    by_repo = collections.defaultdict(set)
    tool_deps = set()
    for p in sorted(needed):
        tool = under(p, cipd_paths | gcs_paths)
        repo = under(p, set(git_deps))
        if tool and (not repo or len(tool) >= len(repo)):
            tool_deps.add(tool)
        elif repo:
            by_repo[repo].add(p)

    manifest = {
        "comment": "Generated by tools/export_manifest.py. Do not edit by hand.",
        "chromium_version": ".".join(
            l.split("=")[1] for l in open(os.path.join(src, "chrome", "VERSION")).read().split()),
        "platform": opts.platform,
        "git": [], "cipd": [], "gcs": [], "sha1_downloads": [],
    }
    gen_dir = os.path.join(ENGINE_DIR, "generated")
    shutil.rmtree(gen_dir, ignore_errors=True)
    generated, sha1_files = [], []

    # Hooks that fetch single files by their checked-in .sha1.
    sha1_buckets = {}
    for hook, vars_ in reader.hooks:
        action = hook.get("action", [])
        if any("download_from_google_storage" in a for a in action) and "-s" in action:
            if reader.active(hook.get("condition"), vars_):
                bucket = action[action.index("--bucket") + 1]
                sha1_buckets[action[action.index("-s") + 1][:-len(".sha1")]] = bucket

    for repo in sorted(by_repo, key=lambda r: (r.count("/"), r)):
        url_rev = git_deps[repo]
        url, _, rev = url_rev.partition("@")
        repo_dir = os.path.join(checkout, repo)
        head = run(["git", "-C", repo_dir, "rev-parse", "HEAD"]).decode().strip()
        if repo == "src":
            url, rev = UPSTREAM_SRC_URL, head
        elif rev and head != rev:
            log(f"WARNING: {repo} is at {head[:12]}, DEPS pins {rev[:12]}; using HEAD")
            rev = head
        tracked = tracked_files(repo_dir)
        rel = {p[len(repo) + 1:] for p in by_repo[repo]}
        keep = set()
        # Tool folders (CIPD/GCS) inside this repo must be inside the sparse
        # cone too: when the cone changes, git deletes ignored files outside it.
        for tool in tool_deps:
            if under(tool, set(git_deps)) == repo:
                keep.add(tool[len(repo) + 1:] + "/x")
        for r in rel:
            if r.endswith("/"):
                keep.add(r + "x")  # whole directory
            elif r in tracked:
                keep.add(r)
            elif r.startswith(".git/") or "/.git/" in r:
                continue  # git's own files (angle reads .git/HEAD): git makes them
            elif os.path.isfile(os.path.join(repo_dir, r)):
                full = repo + "/" + r
                if full in sha1_buckets:
                    sha1 = open(os.path.join(checkout, full + ".sha1")).read().strip()
                    sha1_files.append({"path": full, "bucket": sha1_buckets[full], "sha1": sha1})
                    keep.add(r + ".sha1")
                else:
                    generated.append(full)
        manifest["git"].append({"path": repo, "url": url, "revision": rev,
                                "cone": cone_dirs(keep), "files": len(keep)})

    for g in sorted(generated):
        dst = os.path.join(gen_dir, *g.split("/"))
        os.makedirs(os.path.dirname(dst), exist_ok=True)
        shutil.copyfile(os.path.join(checkout, *g.split("/")), dst)
    manifest["generated"] = sorted(generated)
    manifest["sha1_downloads"] = sorted(sha1_files, key=lambda x: x["path"])

    for path in sorted(tool_deps):
        if path not in reader.deps:
            log(f"WARNING: no DEPS entry for {path}")
            continue
        dep, vars_ = reader.deps[path]
        if dep.get("dep_type") == "cipd":
            for pkg in dep["packages"]:
                if reader.active(pkg.get("condition"), vars_):
                    manifest["cipd"].append({
                        "path": path,
                        "package": reader.fmt(pkg["package"], vars_),
                        "version": reader.fmt(pkg["version"], vars_)})
        elif dep.get("dep_type") == "gcs":
            for obj in dep["objects"]:
                if reader.active(obj.get("condition"), vars_):
                    item = {"path": path, "bucket": dep["bucket"],
                            "object": obj["object_name"], "sha256": obj["sha256sum"],
                            "size": obj["size_bytes"]}
                    if obj.get("output_file"):
                        item["output_file"] = obj["output_file"]
                    manifest["gcs"].append(item)

    # Local changes to Chromium files become patches.
    patch_dir = os.path.join(ENGINE_DIR, "patches")
    shutil.rmtree(patch_dir, ignore_errors=True)
    patches = []
    for entry in manifest["git"]:
        repo_dir = os.path.join(checkout, entry["path"])
        diff = run(["git", "-C", repo_dir, "diff", "--binary", "HEAD"])
        if diff.strip():
            os.makedirs(patch_dir, exist_ok=True)
            name = entry["path"].replace("/", "_") + ".patch"
            with open(os.path.join(patch_dir, name), "wb") as f:
                f.write(diff)
            patches.append({"repo": entry["path"], "file": name})
    manifest["patches"] = patches

    with open(os.path.join(ENGINE_DIR, "manifest.json"), "w", encoding="utf-8",
              newline="\n") as f:
        json.dump(manifest, f, indent=1)
        f.write("\n")

    log(f"git repos: {len(manifest['git'])}, cipd packages: {len(manifest['cipd'])}, "
        f"gcs objects: {len(manifest['gcs'])}, sha1 files: {len(sha1_files)}, "
        f"generated files: {len(generated)}, patches: {len(patches)}")


if __name__ == "__main__":
    main()
