param(
    [ValidateSet('Debug', 'Release')]
    [string]$Configuration = 'Debug'
)

$ErrorActionPreference = 'Stop'
$repoRoot = Split-Path $PSScriptRoot -Parent
$emsdkRoot = if ($env:EMSDK) { $env:EMSDK } else { 'C:\CodingStuff\GameDev\Tools\emsdk' }
$environmentScript = Join-Path $emsdkRoot 'emsdk_env.ps1'

if (-not (Test-Path $environmentScript)) {
    throw "Emscripten SDK not found at '$emsdkRoot'. See docs/PLATFORMS.md."
}

. $environmentScript | Out-Null
$buildDirectory = Join-Path $repoRoot "build\web-$($Configuration.ToLowerInvariant())"

& emcmake cmake -S $repoRoot -B $buildDirectory -G Ninja `
    "-DCMAKE_BUILD_TYPE=$Configuration" `
    '-DGLITCHBONG_BUILD_TESTS=OFF' `
    '-DGLITCHBONG_WARNINGS_AS_ERRORS=ON'
if ($LASTEXITCODE -ne 0) {
    throw "Web CMake configure failed with exit code $LASTEXITCODE."
}

cmake --build $buildDirectory --parallel
if ($LASTEXITCODE -ne 0) {
    throw "Web build failed with exit code $LASTEXITCODE."
}

Write-Host "Web game: $buildDirectory\bin\GlitchBongSandbox.html"
Write-Host "Serve it with: emrun --no_browser --port 8080 '$buildDirectory\bin\GlitchBongSandbox.html'"

