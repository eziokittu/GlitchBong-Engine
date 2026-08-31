param(
    [string]$SdkRoot = $(
        if ($env:ANDROID_SDK_ROOT) { $env:ANDROID_SDK_ROOT }
        elseif ($env:ANDROID_HOME) { $env:ANDROID_HOME }
        else { 'C:\CodingStuff\GameDev\Tools\android-sdk' }
    )
)

$ErrorActionPreference = 'Stop'
$javaHome = if ($env:JAVA_HOME) {
    $env:JAVA_HOME
} else {
    [Environment]::GetEnvironmentVariable('JAVA_HOME', 'Machine')
}
$sdkManager = Join-Path $SdkRoot 'cmdline-tools\latest\bin\sdkmanager.bat'

if (-not $javaHome -or -not (Test-Path (Join-Path $javaHome 'bin\java.exe'))) {
    throw 'JDK 17 was not found. Install Microsoft OpenJDK 17 and set JAVA_HOME.'
}
if (-not (Test-Path $sdkManager)) {
    throw "Android command-line tools were not found at '$sdkManager'."
}

$env:JAVA_HOME = $javaHome
& $sdkManager --sdk_root=$SdkRoot --licenses
if ($LASTEXITCODE -ne 0) { throw 'Android SDK licenses were not accepted.' }

& $sdkManager --sdk_root=$SdkRoot `
    'platform-tools' `
    'platforms;android-35' `
    'build-tools;34.0.0' `
    'build-tools;35.0.0' `
    'ndk;28.2.13676358' `
    'cmake;3.31.6'
if ($LASTEXITCODE -ne 0) { throw 'Android SDK package installation failed.' }

[Environment]::SetEnvironmentVariable('ANDROID_HOME', $SdkRoot, 'User')
[Environment]::SetEnvironmentVariable('ANDROID_SDK_ROOT', $SdkRoot, 'User')
Write-Host 'Android tools installed. Restart the VS Code terminal before building.'
