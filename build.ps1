# Copyright 2026 George Raftopoulos
# Use of this source code is governed by a BSD-style license that can be
# found in the LICENSE file.

# Builds kenochrome. Arguments are passed to tools/build.py, for example:
#   .\build.ps1            # build kenochrome
#   .\build.ps1 -j 8       # with at most 8 parallel jobs
$ErrorActionPreference = "Stop"
$engine = Split-Path (Split-Path $PSScriptRoot -Parent) -Parent
$python = Join-Path $engine "src\third_party\cpython3\host\bin\python3.exe"
if (-not (Test-Path $python)) { throw "Run .\bootstrap.ps1 first." }
& $python -u (Join-Path $PSScriptRoot "tools\build.py") @args
exit $LASTEXITCODE
