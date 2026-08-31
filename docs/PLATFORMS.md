# Building and running on each platform

All commands below run in VS Code's PowerShell terminal from the repository
root. Visual Studio is not required.

## Windows

Requirements installed for this workspace:

- CMake and Ninja generate and run the build;
- MinGW-w64 GCC compiles C and C++;
- GDB debugs native builds;
- the VS Code C/C++ and CMake Tools extensions provide editor integration.

Configure, compile, test, and run:

```powershell
cmake --preset windows-debug
cmake --build --preset windows-debug --parallel
ctest --preset windows-debug
.\build\windows-debug\bin\GlitchBongSandbox.exe
```

For an optimized build:

```powershell
cmake --preset windows-release
cmake --build --preset windows-release --parallel
.\build\windows-release\bin\GlitchBongSandbox.exe
```

The build copies `assets/` beside the executable automatically.

## Android

The command-line Android build uses JDK 17, SDK platform 35, build-tools 35
(plus build-tools 34 for Android Gradle Plugin compatibility), NDK r28c,
Android's CMake 3.31.6, and the checked-in Gradle wrapper. Android Studio is not
required.

On a new machine, install JDK 17 and Android's official command-line tools, put
them under an SDK root, then run the interactive package/license setup:

```powershell
.\scripts\setup-android.ps1
```

Build the debug APK:

```powershell
.\scripts\build-android.ps1
```

The APK is written to:

```text
android/app/build/outputs/apk/debug/app-debug.apk
```

Connect a phone with USB debugging enabled, verify it, and install:

```powershell
adb devices
adb install -r .\android\app\build\outputs\apk\debug\app-debug.apk
```

View native and SDL log output:

```powershell
adb logcat -s SDL DEBUG
```

The starter APK builds `arm64-v8a`, which covers modern 64-bit Android phones.
Additional ABIs can be added to `android/app/build.gradle`. A store release also
needs your own signing key, versioning, icons, privacy review, and testing on
physical devices.

## Browser / WebGL 2

Emscripten compiles the C++ code to WebAssembly and maps SDL's rendering API to
WebGL 2. Build with:

```powershell
.\scripts\build-web.ps1
```

Serve it through HTTP; browsers do not reliably run WebAssembly directly from a
`file:` URL:

```powershell
.\scripts\serve-web.ps1
```

Then open `http://localhost:8080/GlitchBongSandbox.html`. The output directory
contains HTML, JavaScript, WebAssembly, and preloaded asset data. Deploy all of
those files together and configure the server to serve `.wasm` as
`application/wasm`.

The browser controls its own audio policy, so the first sound may require a
click, touch, or key press. Web builds also cannot block in a traditional
infinite C++ loop; SDL's callback entry point lets the browser schedule each
frame correctly.

## VS Code workflow

Open the repository folder itself in VS Code. The CMake extension can select
`windows-debug`, configure, build, and launch targets from the status bar. The
terminal commands above remain the source of truth and are useful when teaching
or diagnosing a build.

For Android and web, use the PowerShell scripts from VS Code's terminal. They
set the platform environment and keep platform-specific build files outside the
engine source folders.
