# Build OryvexOS.exe from source using MSYS2 UCRT64 (mingw-w64-ucrt-x86_64-gcc).
# Usage:
#   powershell -ExecutionPolicy Bypass -File build.ps1 [-msys C:\msys64] [-DebugBuild]
param(
    [string]$msys = 'C:\msys64',
    [switch]$DebugBuild
)

$ErrorActionPreference = 'Stop'
$bin = Join-Path $msys 'ucrt64\bin'
if (-not (Test-Path "$bin\g++.exe")) {
    Write-Error "g++.exe not found in $bin. Install MSYS2 and run: pacman -S mingw-w64-ucrt-x86_64-gcc"
    exit 1
}

$env:Path = "$bin;$env:Path"
Set-Location $PSScriptRoot
New-Item -ItemType Directory -Force -Path "build" | Out-Null

$sw = [System.Diagnostics.Stopwatch]::StartNew()
Write-Host "[OryvexOS] Compiling Windows resources (resources/icona.rc)..."
& "$bin\windres.exe" -I resources resources/icona.rc -O coff -o build/icona.o
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }

$outExe = if ($DebugBuild) { "OryvexOS-debug.exe" } else { "OryvexOS.exe" }
$optFlags = if ($DebugBuild) { @('-O0', '-g', '-DORYVEXOS_PROVE') } else { @('-O2') }

Write-Host "[OryvexOS] Building $outExe..."
$argsList = @() + $optFlags + @(
    '-std=gnu++20', '-Wall', '-Isrc', '-municode', '-mwindows',
    'src/oryvexos.cpp', 'build/icona.o', '-o', $outExe,
    '-ld3d11', '-ldxgi', '-ldcomp', '-ld3dcompiler', '-ld2d1', '-ldwrite', '-ldwmapi',
    '-luser32', '-lgdi32', '-lshell32', '-lole32', '-loleaut32', '-lversion',
    '-lpropsys', '-luuid', '-liphlpapi', '-lwindowscodecs', '-lruntimeobject',
    '-lpowrprof', '-lshlwapi', '-lshcore', '-lsetupapi', '-lwinmm', '-ldxva2',
    '-lwinhttp', '-lcomdlg32', '-lbcrypt', '-static'
)
& "$bin\g++.exe" @argsList
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }

$sw.Stop()
$sizeMB = [math]::Round((Get-Item $outExe).Length / 1MB, 2)
Write-Host "[OryvexOS] Built $outExe ($sizeMB MB) in $([math]::Round($sw.Elapsed.TotalSeconds, 2))s"
