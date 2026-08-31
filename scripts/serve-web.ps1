param([int]$Port = 8080)

$ErrorActionPreference = 'Stop'
$repoRoot = Split-Path $PSScriptRoot -Parent
$emsdkRoot = if ($env:EMSDK) { $env:EMSDK } else { 'C:\CodingStuff\GameDev\Tools\emsdk' }
. (Join-Path $emsdkRoot 'emsdk_env.ps1') | Out-Null

$page = Join-Path $repoRoot 'build\web-debug\bin\GlitchBongSandbox.html'
if (-not (Test-Path $page)) {
    throw 'Web build not found. Run scripts/build-web.ps1 first.'
}

& emrun --no_browser --port $Port $page
