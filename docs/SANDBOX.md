# Sandbox tour

The sandbox is a small executable demonstration, not a separate engine. Its
code lives in `sandbox/src`, links the `GlitchBongEngine` library, and uses the
same public API that future games use.

## Run it

```powershell
cmake --preset windows-debug
cmake --build --preset windows-debug --parallel
.\build\windows-debug\bin\GlitchBongSandbox.exe
```

## Controls

| Action | Keyboard | Gamepad / pointer |
|---|---|---|
| Move | WASD or arrow keys | Left stick or hold/touch toward a direction |
| Play tone | Space | South/primary button |
| Debug collision bounds | F3 | DEBUG UI button |
| Quit | Escape or close window | System back/close action |

## What each part demonstrates

- The animated runner comes from one four-frame sprite sheet.
- The camera follows the player through a world larger than the screen.
- Static rectangles stop the player using `moveAndSlide` collision.
- The top overlay is screen-space UI while the room is world-space rendering.
- The title/help lines are SDL_ttf text textures.
- The DEBUG control is the reusable pointer/touch `Button`.
- The beep is generated procedurally and played through pooled SDL_mixer tracks.
- Keyboard, gamepad, mouse, and touch all feed the same scene logic.

Read the code in this order:

1. `sandbox/src/main.cpp` — application configuration and first scene.
2. `sandbox/src/SandboxScene.hpp` — the state owned by the example.
3. `SandboxScene::onEnter` — one-time asset and animation setup.
4. `SandboxScene::fixedUpdate` — input, movement, collision, and camera logic.
5. `SandboxScene::render` — world drawing followed by screen-space UI.

That order mirrors how to reason about a new game: launch it, identify its
persistent state, initialize content, update rules, then draw the result.

