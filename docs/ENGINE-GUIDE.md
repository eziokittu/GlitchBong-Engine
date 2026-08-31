# GlitchBong Engine guide

GlitchBong Engine is a small C++20 framework for 2D games. It deliberately does
not imitate a large editor-driven engine. A game is normal C++ code: SDL handles
the operating-system layer, GlitchBong supplies reusable game systems, and a
`Scene` contains the rules for one screen or level.

## Runtime flow

Every frame follows this path:

```text
Operating system / browser
          |
       SDL events
          |
   Application + Input
          |
      SceneManager
      /     |      \
 events  fixedUpdate  render
             |          |
       game rules     Renderer
             |          |
      collision,      SDL GPU /
      animation       WebGL output
```

`Application` owns the long-lived engine services. It starts SDL, creates the
window and renderer, opens the audio system, creates an `EngineContext`, and
runs the scene stack. On exit it destroys resources in the reverse order.

The simulation uses a fixed time step. Rendering speed may vary, but movement
and collision receive the same-sized step each update. That makes a shooter feel
consistent on a fast PC, a phone, and a browser.

## Engine modules

### Core and scenes

- `Application` owns startup, the main loop, timing, and shutdown.
- `ApplicationConfig` holds the title, logical resolution, update rate, and
  audio-track count.
- `EngineContext` gives scenes references to rendering, input, assets, audio,
  and scene navigation without global variables.
- `Scene` is the interface a game implements.
- `SceneManager` can push, pop, or replace scenes. This supports a title screen,
  gameplay, pause overlay, inventory, and game-over screen.

Scene changes are deferred until a safe point. A scene may request replacement
while updating without destroying itself in the middle of its own function.

### Rendering, textures, and cameras

- `Renderer` draws filled/outlined rectangles and textured sprites.
- `Texture` is an owning RAII wrapper around `SDL_Texture`.
- `AssetManager::loadTexture()` loads PNG, JPEG, SVG, QOI, GIF, BMP, and TGA
  images through SDL_image and shares repeated loads.
- `Camera2D` converts world coordinates into screen coordinates and supports
  position and zoom.
- SDL's logical presentation keeps the game coordinate system stable when the
  real window or phone screen has a different size.

For a top-down shooter, actors and walls live in world coordinates. Apply the
camera only when drawing. UI stays in screen coordinates, so health bars and
buttons do not move with the world.

### Animation

`AnimationClip` is a sequence of source rectangles and frame durations.
`Animator` advances through that sequence and exposes the current frame. A
sprite sheet is one texture containing several frames; the source rectangle
selects which frame is drawn.

The sandbox's SVG contains four 32 by 32 frames. This same mechanism can drive
idle, run, attack, reload, hurt, and death clips. A production character will
usually own a small state machine that chooses which clip the animator plays.

### Input

`Input` unifies:

- keyboard keys, including down, just-pressed, and just-released states;
- mouse position and button transitions;
- normalized touch input;
- gamepad buttons, transitions, and analogue axes.

Use a down state for continuous actions such as movement. Use a just-pressed
state for one-shot actions such as firing, opening a menu, or playing a sound.
The platform-specific SDL events stay below this interface.

### UI and text

- `Font` owns a TrueType font loaded through SDL_ttf.
- `TextLabel` rasterizes text only when its font, text, or color changes, then
  reuses the resulting texture.
- `Button` combines a rectangle, label, hover/held state, and pointer click.

These are deliberately small primitives, not a full visual UI editor. They are
enough to build HUD text, menus, pause screens, inventory slots, and mobile
controls. Layout panels, sliders, focus navigation, and text input are sensible
future additions when a real game needs them.

### Audio

`AudioSystem` opens SDL_mixer, keeps a fixed pool of reusable playback tracks,
loads sounds by asset-relative path, and can play, loop, gain-adjust, fade-stop,
or procedurally generate a tone. The configured lightweight codecs cover WAV,
AIFF, VOC, AU, Ogg Vorbis, and MP3.

Short effects should normally be predecoded. Long music can be loaded without
predecoding to reduce memory use. The sandbox creates its beep in memory, so no
sound file is required.

### Math, movement, and collision

`Vec2` represents positions, directions, and velocity. `Rect` represents axis-
aligned bounds. The collision module provides overlap checks and
`moveAndSlide()`, which moves an actor separately on each axis and prevents it
from passing through static rectangles.

This is intentionally a simple kinematic physics layer suited to walls,
players, enemies, pickups, doors, and bullets in a top-down roguelike. It is not
a rigid-body simulator: there is no mass, torque, joints, or continuous
high-speed collision yet. Spatial partitioning and swept bullet tests should be
added when profiling a larger level shows they are needed.

### Assets and memory ownership

`AssetPath` hides platform differences:

- desktop: assets copied beside the executable;
- Android: files packaged in the APK's assets;
- web: files preloaded into Emscripten's `/assets` virtual filesystem.

Engine-owned SDL resources use destructors, so leaving scope releases them.
Games hold textures and fonts with `std::shared_ptr`; the asset manager keeps
`std::weak_ptr` cache entries, which prevents duplicate loads without forcing
unused assets to stay alive. Scenes are held by `std::unique_ptr`, expressing
single ownership. This RAII design is the engine's memory-management system;
manual `new` and `delete` are unnecessary in normal game code.

### Debugging

The engine logs subsystem startup, warnings, and SDL errors. The sandbox's F3 or
DEBUG-button overlay displays collision boundaries. CMake enables strong compiler
warnings, and the Windows debug preset treats engine warnings as errors. Tests
exercise collision, rectangle, camera, and animation behavior.

## What you can make

The present foundation is a good fit for top-down shooters, action roguelikes,
arena survival games, puzzle games, platform prototypes, visual arcade games,
and menu-driven 2D games. The planned roguelike can build rooms from rectangles
or a tile map, animate the player and enemies, use camera-following world
rendering, create HUD/menu scenes, accept keyboard/gamepad/touch control, and
play effects and music.

Large commercial games will eventually need game-specific systems above this
foundation: tile-map importing, particles, object pooling, ECS or another entity
model, save data, deterministic random seeds, navigation, localization, richer
UI layout, profiling, and platform release/signing. They should be added when a
game milestone requires them rather than as unused abstractions.

## How to explain the engine to someone else

A concise explanation is:

> SDL3 talks to Windows, Android, and the browser. GlitchBong Engine wraps those
> low-level services in small C++ objects for scenes, drawing, input, assets,
> sound, animation, and collision. The game implements a scene, updates its
> world at a fixed rate, and renders the resulting state. CMake builds the same
> source graph with a platform-specific compiler.

The most important boundary is that the engine supplies reusable mechanisms;
the game supplies content and rules. `Renderer` knows how to draw a sprite, but
the roguelike decides which enemy exists, when it shoots, and what happens when
a bullet hits.

