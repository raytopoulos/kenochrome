#!/usr/bin/env bash
# Copyright 2026 George Raftopoulos
# Use of this source code is governed by a BSD-style license that can be
# found in the LICENSE file.

# Builds kenochrome. Arguments are passed to tools/build.py (e.g. -j 8).
set -euo pipefail
repo="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
engine="$(dirname "$(dirname "$repo")")"
python="$engine/src/third_party/cpython3/host/bin/python3"
[[ -x "$python" ]] || { echo "Run ./bootstrap.sh first." >&2; exit 1; }
exec "$python" -u "$repo/tools/build.py" "$@"
