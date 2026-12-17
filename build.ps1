# Build OryvexOS.exe from source using MSYS2 UCRT64 (mingw-w64-ucrt-x86_64-gcc).
# Usage:
#   powershell -ExecutionPolicy Bypass -File build.ps1 [-msys C:\msys64] [-DebugBuild] [-Version 2.0.2]
param(
    [string]$msys = 'C:\msys64',
    [switch]$DebugBuild,
    [string]$Version = ''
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

# Resolve version from -Version param or latest git v* tag (fallback: 2.0.0)
$verStr = $Version.Trim().TrimStart('v')
if (-not $verStr) {
    try {
        $latestTag = (& git tag -l "v*" --sort=-v:refname 2>$null | Select-Object -First 1)
        if ($latestTag -and $latestTag.Trim() -match '^v(\d+\.\d+\.\d+)$') {
            $verStr = $Matches[1]
        }
    } catch {}
}
if ($verStr -notmatch '^(\d+)\.(\d+)\.(\d+)$') {
    $verStr = '2.0.0'
    $null = $verStr -match '^(\d+)\.(\d+)\.(\d+)$'
}
$verMajor = [int]$Matches[1]
$verMinor = [int]$Matches[2]
$verPatch = [int]$Matches[3]

$sw = [System.Diagnostics.Stopwatch]::StartNew()
Write-Host "[OryvexOS] Compiling Windows resources (resources/icona.rc) for version $verStr..."
& "$bin\windres.exe" `
    "-DORYVEX_VER_MAJOR=$verMajor" `
    "-DORYVEX_VER_MINOR=$verMinor" `
    "-DORYVEX_VER_PATCH=$verPatch" `
    -I resources resources/icona.rc -O coff -o build/icona.o
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }

$outExe = if ($DebugBuild) { "OryvexOS-debug.exe" } else { "OryvexOS.exe" }
$optFlags = if ($DebugBuild) { @('-O0', '-g', '-DORYVEXOS_PROVE') } else { @('-O2') }

Write-Host "[OryvexOS] Building $outExe (v$verStr)..."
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
Write-Host "[OryvexOS] Built $outExe v$verStr ($sizeMB MB) in $([math]::Round($sw.Elapsed.TotalSeconds, 2))s"
