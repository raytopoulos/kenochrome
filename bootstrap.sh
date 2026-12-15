#!/usr/bin/env bash
# Copyright 2026 George Raftopoulos
# Use of this source code is governed by a BSD-style license that can be
# found in the LICENSE file.

# Sets up everything needed to build kenochrome on Linux.
#   git clone https://github.com/raytopoulos/kenochrome kenochrome/src/kenochrome
#   cd kenochrome/src/kenochrome && ./bootstrap.sh
# The Chromium subset goes around this repository (../..). Needs git and curl.
# Python is downloaded (pinned) on first run. Arguments go to tools/bootstrap.py.
set -euo pipefail

repo="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
parent="$(dirname "$repo")"
if [[ "$(basename "$parent")" != src || "$(basename "$repo")" != kenochrome ]]; then
  echo "This repository must be cloned into a folder named src/kenochrome, e.g." >&2
  echo "  git clone https://github.com/raytopoulos/kenochrome kenochrome/src/kenochrome" >&2
  exit 1
fi
engine="$(dirname "$parent")"
if [[ -e "$engine/.gclient" ]]; then
  echo "$engine is a full Chromium checkout made with gclient: build there with autoninja." >&2
  exit 1
fi
command -v git >/dev/null || { echo "git is required" >&2; exit 1; }
mkdir -p "$engine/.tools"

pins="$repo/engine/tools.json"
pin() { sed -n "s/.*\"$1\": *\"\([^\"]*\)\".*/\1/p" "$pins" | head -n1; }
case "$(uname -m)" in
  x86_64) plat=linux-amd64 ;;
  aarch64|arm64) plat=linux-arm64 ;;
  *) echo "unsupported CPU: $(uname -m)" >&2; exit 1 ;;
esac
version="$(pin cipd_client_version)"
digest="$(pin "$plat")"
[[ -n "$digest" ]] || { echo "no pinned CIPD client for $plat" >&2; exit 1; }

cipd="$engine/.tools/cipd"
if [[ ! -x "$cipd" || "$(cat "$cipd.version" 2>/dev/null)" != "$version" ]]; then
  echo "Downloading the CIPD client..."
  curl -fsSL "https://chrome-infra-packages.appspot.com/client?platform=$plat&version=$version" -o "$cipd.part"
  echo "$digest  $cipd.part" | sha256sum -c --quiet -
  mv "$cipd.part" "$cipd"; chmod +x "$cipd"
  printf '%s' "$version" > "$cipd.version"
fi

python="$engine/src/third_party/cpython3/host/bin/python3"
if [[ ! -x "$python" ]]; then
  echo "Installing the pinned Python..."
  printf '%s\n' '$ParanoidMode CheckPresence' '@Subdir src/third_party/cpython3/host' \
    "$(pin python_package) $(pin python_version)" > "$engine/.tools/python.ensure"
  "$cipd" ensure -root "$engine" -ensure-file "$engine/.tools/python.ensure" -log-level warning
fi

exec "$python" -u "$repo/tools/bootstrap.py" "$@"
