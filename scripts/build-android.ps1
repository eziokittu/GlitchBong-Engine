param(
    [ValidateSet('Debug', 'Release')]
    [string]$Configuration = 'Debug'
)

$ErrorActionPreference = 'Stop'
$repoRoot = Split-Path $PSScriptRoot -Parent
$sdkRoot = if ($env:ANDROID_SDK_ROOT) {
    $env:ANDROID_SDK_ROOT
} elseif ($env:ANDROID_HOME) {
    $env:ANDROID_HOME
} else {
    'C:\CodingStuff\GameDev\Tools\android-sdk'
}

if (-not (Test-Path $sdkRoot)) {
    throw "Android SDK not found at '$sdkRoot'. See docs/PLATFORMS.md."
}

if (-not $env:JAVA_HOME) {
    $env:JAVA_HOME = [Environment]::GetEnvironmentVariable('JAVA_HOME', 'Machine')
}
if (-not $env:JAVA_HOME -or -not (Test-Path (Join-Path $env:JAVA_HOME 'bin\java.exe'))) {
    throw 'JDK 17 was not found. Install Microsoft OpenJDK 17 and set JAVA_HOME.'
}

$escapedSdk = $sdkRoot.Replace('\', '\\')
Set-Content -LiteralPath (Join-Path $repoRoot 'android\local.properties') -Value "sdk.dir=$escapedSdk"

$task = if ($Configuration -eq 'Release') { 'assembleRelease' } else { 'assembleDebug' }
Push-Location (Join-Path $repoRoot 'android')
try {
    & .\gradlew.bat --no-daemon ":app:$task"
    if ($LASTEXITCODE -ne 0) {
        throw "Android Gradle build failed with exit code $LASTEXITCODE."
    }
} finally {
    Pop-Location
}

$variant = $Configuration.ToLowerInvariant()
$apk = Join-Path $repoRoot "android\app\build\outputs\apk\$variant\app-$variant.apk"
Write-Host "Android package: $apk"

