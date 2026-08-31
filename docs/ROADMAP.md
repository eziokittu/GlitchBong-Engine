# GlitchBong Engine roadmap

Each milestone should end with a runnable sandbox, focused automated tests, and a short lesson.
Nothing here is considered implemented until its milestone is complete.

## Completed

1. **Portable foundation:** SDL callback lifecycle, fixed updates, logical-resolution rendering,
   scene stack, AABB movement/collision, RAII ownership, Windows build, and tests.
2. **Assets and presentation:** cached cross-platform paths, SDL_image textures, sprite-sheet
   animation, camera, SDL_ttf fonts, text labels, and pointer/touch buttons.
3. **Input and audio:** keyboard, mouse, touch, gamepad axes/transitions, SDL_mixer playback tracks,
   lightweight file codecs, and procedural tones.
4. **Platform hosts:** Android Gradle/SDL activity package and Emscripten WebGL 2 shell, preload,
   and build scripts.

## Next

5. **Roguelike gameplay objects:** lightweight entities/components, transforms, layers, object pools
   for bullets, spatial collision queries.
6. **Content pipeline:** tile-map import, animation state machines, particles, hot reload in debug
   builds, placeholders, and validation.
7. **UI and accessibility:** anchored layouts, panels, sliders, keyboard/gamepad focus, HUD,
   remapping, and scalable text.
8. **Persistence:** settings, save files, deterministic run seeds, Android storage, and browser
   persistent storage.
9. **Developer tools:** structured logs, frame timing, collision/spatial overlays, inspector, and
   memory/performance counters.
10. **Roguelike vertical slice:** one room, player aiming/shooting, enemy, pickups, and procedural
   encounter seed.
11. **Platform release hardening:** Android signing/store assets and physical-device checks; browser
    audio unlock, deployment headers, persistent data, and Chrome/Firefox/mobile checks.

## Dependency rule

Prefer SDL's built-in facilities and the C++ standard library. Add a third-party library only when
it removes substantial tested work, is actively maintained, supports Windows/Android/Emscripten,
and can be pinned reproducibly. SDL_image, SDL_mixer, SDL_ttf, FreeType, and their selected
single-file codecs are fetched at pinned versions by CMake.
