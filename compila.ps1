# Compatibility wrapper for build.ps1
param([string]$msys = 'C:\msys64', [switch]$DebugBuild)
& (Join-Path $PSScriptRoot 'build.ps1') -msys $msys -DebugBuild:$DebugBuild
exit $LASTEXITCODE
