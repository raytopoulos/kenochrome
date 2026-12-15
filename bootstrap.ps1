# Copyright 2026 George Raftopoulos
# Use of this source code is governed by a BSD-style license that can be
# found in the LICENSE file.

# Sets up everything needed to build kenochrome on Windows.
#
#   git clone https://github.com/raytopoulos/kenochrome kenochrome\src\kenochrome
#   cd kenochrome\src\kenochrome
#   .\bootstrap.ps1
#
# The Chromium subset is placed around this repository (in ..\..), the same
# layout Chromium uses. Needs git and Visual Studio 2026 (see README.md).
# Python is downloaded (pinned) on first run, so no system Python is needed.
# Arguments are passed to tools/bootstrap.py (see its --help).
$ErrorActionPreference = "Stop"
$ProgressPreference = "SilentlyContinue"   # makes Invoke-WebRequest much faster
[Net.ServicePointManager]::SecurityProtocol = [Net.SecurityProtocolType]::Tls12

$Repo = $PSScriptRoot
$Parent = Split-Path $Repo -Parent
if ((Split-Path $Parent -Leaf) -ne "src" -or (Split-Path $Repo -Leaf) -ne "kenochrome") {
  throw ("This repository must be cloned into a folder named src\kenochrome, e.g.`n" +
         "  git clone https://github.com/raytopoulos/kenochrome kenochrome\src\kenochrome`n" +
         "It is at $Repo")
}
$EngineDir = Split-Path $Parent -Parent
if (Test-Path (Join-Path $EngineDir ".gclient")) {
  throw "$EngineDir is a full Chromium checkout made with gclient: build there with autoninja."
}

if (-not (Get-Command git -ErrorAction SilentlyContinue)) {
  throw "git was not found. Install Git for Windows first: https://git-scm.com/download/win"
}

$pins = Get-Content (Join-Path $Repo "engine\tools.json") -Raw | ConvertFrom-Json
$tools = Join-Path $EngineDir ".tools"
New-Item -ItemType Directory -Force $tools | Out-Null

# 1. The CIPD client (Chromium's package installer), pinned by hash.
$cipd = Join-Path $tools "cipd.exe"
$stamp = "$cipd.version"
if (-not ((Test-Path $cipd) -and (Test-Path $stamp) -and ((Get-Content $stamp -Raw) -eq $pins.cipd_client_version))) {
  Write-Host "Downloading the CIPD client..."
  $url = "https://chrome-infra-packages.appspot.com/client?platform=windows-amd64&version=$($pins.cipd_client_version)"
  Invoke-WebRequest -UseBasicParsing -Uri $url -OutFile "$cipd.part"
  $hash = (Get-FileHash "$cipd.part" -Algorithm SHA256).Hash.ToLower()
  if ($hash -ne $pins.cipd_client_sha256.'windows-amd64') {
    Remove-Item "$cipd.part"
    throw "CIPD client hash mismatch (got $hash)"
  }
  Move-Item -Force "$cipd.part" $cipd
  Set-Content -NoNewline -Path $stamp -Value $pins.cipd_client_version
}

# 2. The pinned Python, in the same place Chromium's build expects it.
$python = Join-Path $EngineDir "src\third_party\cpython3\host\bin\python3.exe"
if (-not (Test-Path $python)) {
  Write-Host "Installing the pinned Python..."
  $ensure = Join-Path $tools "python.ensure"
  @(
    '$ParanoidMode CheckPresence',
    '@Subdir src/third_party/cpython3/host',
    "$($pins.python_package) $($pins.python_version)"
  ) | Set-Content -Encoding ascii $ensure
  & $cipd ensure -root $EngineDir -ensure-file $ensure -log-level warning
  if ($LASTEXITCODE -ne 0) { throw "installing Python failed" }
}

# 3. Everything else.
& $python -u (Join-Path $Repo "tools\bootstrap.py") @args
exit $LASTEXITCODE
