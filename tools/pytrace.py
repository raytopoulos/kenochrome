# Copyright 2026 George Raftopoulos
# Use of this source code is governed by a BSD-style license that can be
# found in the LICENSE file.

"""Run a Python script and record every file it opens or imports.

usage: python3 pytrace.py <log> <script> [args...]
"""
import os, runpy, sys

log_path = sys.argv[1]
seen = set()


def hook(event, args):
    if event == "open" and args and isinstance(args[0], (str, bytes)):
        p = args[0]
        if isinstance(p, bytes):
            p = p.decode("utf-8", "replace")
        seen.add(os.path.abspath(p))
    elif event in ("os.listdir", "os.scandir") and args and isinstance(args[0], str):
        seen.add(os.path.abspath(args[0]) + os.sep)


sys.addaudithook(hook)
script = sys.argv[2]
sys.argv = sys.argv[2:]
sys.path.insert(0, os.path.dirname(os.path.abspath(script)))
try:
    runpy.run_path(script, run_name="__main__")
finally:
    for m in list(sys.modules.values()):
        f = getattr(m, "__file__", None)
        if f:
            seen.add(os.path.abspath(f))
    with open(log_path, "w", encoding="utf-8") as f:
        f.write("\n".join(sorted(seen)))
