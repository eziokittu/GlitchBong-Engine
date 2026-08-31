# GlitchBong Engine

GlitchBong Engine is a small, reusable C++20 framework for 2D games. The same game code builds for
Windows, Android, and WebAssembly/WebGL 2 without Visual Studio. It is being grown through a
playable top-down roguelike-shooter sandbox rather than as a large editor-driven engine.

The current `0.2.0` foundation includes:

- SDL 3.4.10 fetched and pinned by CMake
- SDL_image 3.4.4, SDL_ttf 3.2.2/FreeType, and SDL_mixer 3.2.4
- an SDL callback-based lifecycle for desktop, Android, and browser main loops
- a resizable, high-DPI window with a 960x540 letterboxed logical canvas
- fixed 120 Hz game updates separated from rendering
- textures, sprite-sheet animation, tinting, and a following 2D camera
- keyboard, mouse, touch, and gamepad input with transition states
- TrueType UI text and pointer/touch buttons
- WAV/Ogg/MP3 audio, pooled playback tracks, and procedural tones
- a deferred scene stack with enter, pause, resume, and exit lifecycle hooks
- vectors, rectangles, AABB collision, and kinematic move-and-slide physics
- cached cross-platform assets, RAII ownership, and deterministic SDL shutdown
- a playable sandbox, automated logic tests, an Android APK host, and a WebGL shell
- VS Code build and GDB debug configuration

## Prerequisites

Installed on this Windows machine:

- GCC/MinGW-w64 (WinLibs, UCRT)
- GDB
- CMake
- Ninja
- Git
- Microsoft OpenJDK 17 and the Android command-line SDK/NDK
- Emscripten SDK for WebAssembly builds

Restart VS Code once after tool installation so its terminal receives the updated `PATH`.
Install the recommended **CMake Tools** and **C/C++** extensions when VS Code prompts you.

## Build and play

From a fresh VS Code terminal in this folder:

```powershell
cmake --preset windows-debug
cmake --build --preset windows-debug
ctest --preset windows-debug
./build/windows-debug/bin/GlitchBongSandbox.exe
```

Or press `Ctrl+Shift+B` to build and `F5` to build and debug.

Android and Web build/run commands are documented in
[docs/PLATFORMS.md](docs/PLATFORMS.md).

Controls:

- `WASD` or arrow keys: move
- left gamepad stick or pointer/touch hold: move
- `Space` or the gamepad south button: play a tone
- `F3`: toggle collision outlines
- `DEBUG` button: toggle collision outlines with mouse or touch
- `Escape`: quit

## Project shape

```text
engine/    reusable engine library and public headers
sandbox/   tiny game used to exercise the engine
tests/     fast headless engine tests
cmake/     dependency and warning policy
docs/      lessons, decisions, and roadmap
assets/    portable sprites, fonts, music, and sound effects
android/   Gradle package and SDL Android activity bridge
web/       responsive browser shell
scripts/   repeatable Android and Web build commands
```

The sandbox depends on the engine. The engine never depends on the sandbox. A future game is
another executable or mobile library that links `GlitchBong::Engine` and supplies its initial
scene.

## Minimal does not mean incomplete

We add a subsystem only when a playable slice needs it, keep its public API small, and test the
logic outside SDL where possible. In particular, normal C++ RAII and smart pointers are the memory
management system until profiling proves a custom allocator is useful.

Start with the [engine guide](docs/ENGINE-GUIDE.md), then use the
[API quick reference](docs/API-QUICK-REFERENCE.md), [sandbox tour](docs/SANDBOX.md),
[first-game tutorial](docs/tutorials/FIRST-GAME.md), and
[platform guide](docs/PLATFORMS.md). The
[build and dependency guide](docs/BUILD-AND-DEPENDENCIES.md) explains CMake and
each installed library. [LEARNING.md](docs/LEARNING.md) explains the
foundational code in more detail, while [ROADMAP.md](docs/ROADMAP.md) tracks what
is intentionally still ahead.
