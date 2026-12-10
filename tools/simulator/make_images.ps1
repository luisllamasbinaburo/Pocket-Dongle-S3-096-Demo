# Copyright (c) 2026 Luis Llamas. SPDX-License-Identifier: AGPL-3.0-only
param([string]$OutputDirectory = '')
$ErrorActionPreference = 'Stop'
if (!$OutputDirectory) { $OutputDirectory = Join-Path $PSScriptRoot '../../docs/images' }
& cmake -S $PSScriptRoot -B "$PSScriptRoot/build"
if ($LASTEXITCODE -ne 0) { throw 'CMake configuration failed.' }
& cmake --build "$PSScriptRoot/build" --config Release
if ($LASTEXITCODE -ne 0) { throw 'Simulator build failed.' }
$simulator = "$PSScriptRoot/build/Release/dongle_demo_sim.exe"
if (!(Test-Path -LiteralPath $simulator)) { $simulator = "$PSScriptRoot/build/dongle_demo_sim" }
& $simulator $OutputDirectory
if ($LASTEXITCODE -ne 0) { throw 'Simulator recording failed.' }
foreach ($name in @('cyan', 'green', 'orange', 'magenta')) {
    & magick "$OutputDirectory/$name.ppm" -strip "$OutputDirectory/$name.png"
    if ($LASTEXITCODE -ne 0) { throw "PNG conversion failed for $name." }
    Remove-Item -LiteralPath "$OutputDirectory/$name.ppm"
}
