# Android host

This directory is the thin Android host for the C++ sandbox. It uses Gradle only
to package the app and SDL3's Java activity bridge. The engine, sandbox, and SDL
companion libraries are still compiled from the repository's root `CMakeLists.txt`.

The Java bridge and Gradle wrapper were copied from the pinned SDL 3.4.10 Android
project template. Game assets are packaged from the repository-level `assets/`
directory. The current starter build targets 64-bit ARM (`arm64-v8a`), Android 5.0
(API 21) and newer.

Run `../scripts/build-android.ps1` from PowerShell. See
`../docs/PLATFORMS.md` for setup, device installation, and debugging commands.
