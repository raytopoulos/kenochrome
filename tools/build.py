#!/usr/bin/env python3
# Copyright 2026 George Raftopoulos
# Use of this source code is governed by a BSD-style license that can be
# found in the LICENSE file.

"""Build kenochrome with the engine set up by tools/bootstrap.py.

Stands in for depot_tools' autoninja: runs gn and siso directly with the
pinned tools from the engine folder, entirely offline (no remote execution,
no telemetry).

  python tools/build.py                 # builds kenochrome
  python tools/build.py -j 8            # limit parallel jobs
  python tools/build.py --gn            # only re-run gn
  python tools/build.py some_target     # any target in kenochrome's graph
  python tools/build.py -- -k 0         # anything after -- goes to siso
"""

import argparse
import os
import subprocess
import sys

REPO_ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
IS_WIN = os.name == "nt"


def engine_dir():
    """This repository sits at <engine>/src/kenochrome."""
    engine = os.path.dirname(os.path.dirname(REPO_ROOT))
    if not os.path.exists(gn_path(engine)):
        sys.exit("No engine yet: run bootstrap.ps1 (Windows) or ./bootstrap.sh (Linux) first.")
    return engine


def tool_env(engine):
    env = dict(os.environ)
    src = os.path.join(engine, "src")
    # Use the locally installed Visual Studio, not Google's internal package.
    env["DEPOT_TOOLS_WIN_TOOLCHAIN"] = "0"
    # Go (dawn's source generator) must use only the pinned toolchain and the
    # code in the engine: no module or toolchain downloads.
    env["GOPROXY"] = "off"
    env["GOTOOLCHAIN"] = "local"
    # The hermetic python first, so scripts never pick up a system python.
    py_bin = os.path.join(src, "third_party", "cpython3", "host", "bin")
    env["PATH"] = py_bin + os.pathsep + env.get("PATH", "")
    for k in ("PYTHONPATH", "PYTHONHOME"):
        env.pop(k, None)
    return env


def gn_path(engine):
    sub = ("win", "gn.exe") if IS_WIN else ("linux64", "gn")
    return os.path.join(engine, "src", "buildtools", *sub)


def run_gn(engine, out_dir):
    src = os.path.join(engine, "src")
    # Only kenochrome's graph is loaded, so the rest of Chromium need not exist.
    cmd = [gn_path(engine), "gen", out_dir, "--root-target=//kenochrome"]
    print("$ " + " ".join(cmd), flush=True)
    res = subprocess.run(cmd, cwd=src, env=tool_env(engine))
    if res.returncode != 0:
        sys.exit(res.returncode)


def main():
    ap = argparse.ArgumentParser(description=__doc__,
                                 formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("targets", nargs="*", default=["kenochrome"])
    ap.add_argument("-C", "--out-dir", default="out/Default")
    ap.add_argument("-j", "--jobs", type=int)
    ap.add_argument("--gn", action="store_true", help="only (re)run gn")
    argv = sys.argv[1:]
    extra = []
    if "--" in argv:
        i = argv.index("--")
        argv, extra = argv[:i], argv[i + 1:]
    opts = ap.parse_args(argv)

    engine = engine_dir()
    src = os.path.join(engine, "src")
    if opts.gn or not os.path.exists(os.path.join(src, opts.out_dir, "build.ninja")):
        run_gn(engine, opts.out_dir)
        if opts.gn:
            return
    siso = os.path.join(src, "third_party", "siso", "cipd", "siso.exe" if IS_WIN else "siso")
    cmd = [siso, "ninja", "--offline", "-C", opts.out_dir] + opts.targets
    if opts.jobs:
        cmd.append(f"-local_jobs={opts.jobs}")
    cmd += extra
    print("$ " + " ".join(cmd), flush=True)
    sys.exit(subprocess.run(cmd, cwd=src, env=tool_env(engine)).returncode)


if __name__ == "__main__":
    main()
