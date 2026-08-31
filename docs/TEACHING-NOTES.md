# Teaching notes

Use this outline for a short explanation or workshop.

## The one-minute version

GlitchBong Engine is a reusable C++ library built over SDL3. SDL talks to the
window, keyboard, touch screen, controller, audio device, and GPU on each
platform. The engine gives that low-level layer game-friendly concepts such as
scenes, textures, animation clips, buttons, cameras, and collision. A game links
the library and writes its own scene logic. CMake describes those targets once
and selects the compiler for Windows, Android, or WebAssembly.

## Five concepts to demonstrate live

1. **State:** show `SandboxScene.hpp`. Everything the level remembers is a
   member: player bounds, walls, camera, animation, labels, and assets.
2. **Update:** show `fixedUpdate`. Input changes state; collision constrains the
   requested movement; no drawing happens here.
3. **Render:** show `render`. It reads state, converts world positions through
   the camera, and sends draw commands. Rendering does not decide game rules.
4. **Ownership:** show `unique_ptr<Scene>` and `shared_ptr<Texture>`. The type
   communicates who keeps a resource alive, and destructors clean it up.
5. **Portability:** show the three build commands. Game C++ stays the same while
   MinGW, the Android NDK, or Emscripten supplies the platform compiler.

## Questions people often ask

### Why make an engine instead of only using SDL?

SDL intentionally exposes portable low-level services. Without an engine layer,
every game repeats its loop, asset lifetime, screen scaling, input transitions,
scene changes, and audio-channel management. GlitchBong centralizes those rules.

### Why not build every possible feature first?

Unused abstractions make a small engine harder to understand and may encode the
wrong assumptions. The current modules are the vertical slice needed to make a
playable 2D game. Tile maps, particles, ECS, saves, and navigation should enter
through actual roguelike milestones and tests.

### Is this a full physics engine?

No. It is kinematic 2D AABB collision: the game requests movement and the engine
slides a rectangle against static walls. That is a simple, predictable fit for
a top-down shooter. A rigid-body library would be appropriate only if the game
requires forces, joints, torque, or complex shapes.

### Why a fixed update?

If movement multiplies by an unpredictable frame duration, collision and game
feel change during frame-rate spikes. Fixed-size simulation steps make behavior
more stable. Rendering still runs as often as the platform allows.

### What exactly does CMake do?

CMake is a build-system generator. The repository's `CMakeLists.txt` files say
which source files form the engine, sandbox, and tests; which include paths they
expose; and which SDL libraries they link. CMake then writes Ninja build rules
for Windows, Android Gradle invokes CMake with the NDK, and Emscripten invokes it
with a WebAssembly toolchain. CMake is not the compiler.

## Suggested live exercise

Change the sandbox player speed, rebuild, and run. Then add one wall, change the
title text, and replace one sprite-sheet frame duration. This demonstrates the
state/update/render boundaries without introducing a second architecture.

The next exercise is a bullet: store position and velocity, create it on a
just-pressed input, advance it during fixed updates, test rectangles against an
enemy, and draw it. That single feature connects input, ownership, physics,
collision, audio, and rendering.

