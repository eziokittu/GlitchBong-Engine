# API quick reference

Include the umbrella header when learning:

```cpp
#include <glitchbong/Engine.hpp>
```

Larger projects may include only the module headers they use.

## Application lifecycle

```cpp
gb::GameBootstrap gb::createGame() {
    return {
        .config = {.title = "My Game",
                   .logicalWidth = 960,
                   .logicalHeight = 540,
                   .fixedUpdateRate = 60.0F,
                   .audioTracks = 24},
        .initialScene = std::make_unique<MyScene>(),
    };
}
```

SDL's callback functions in `sandbox/src/main.cpp` own the portable entry point.
Copy that small file for a new game and change only `createGame()` and its scene
include.

A scene implements these hooks:

```cpp
void onEnter(gb::EngineContext& context) override;
void handleEvent(gb::EngineContext& context, const SDL_Event& event) override;
void fixedUpdate(gb::EngineContext& context, float fixedDeltaSeconds) override;
void render(gb::EngineContext& context, float interpolationAlpha) override;
void onPause(gb::EngineContext& context) override;
void onResume(gb::EngineContext& context) override;
void onExit(gb::EngineContext& context) override;
```

Only `fixedUpdate` and `render` normally contain regular game logic. The other
hooks have default empty implementations.

## Common operations

| Goal | Code |
|---|---|
| Load a texture | `auto texture = context.assets.loadTexture("sprites/player.png");` |
| Load a font | `auto font = context.assets.loadFont("fonts/ui.ttf", 16.0F);` |
| Load sound | `context.audio.load("laser", "audio/laser.wav");` |
| Play sound once | `context.audio.play("laser");` |
| Loop music | `context.audio.play("music", -1, 0.5F);` |
| Read movement key | `context.input.isDown(SDL_SCANCODE_W)` |
| Read one key press | `context.input.wasPressed(SDL_SCANCODE_SPACE)` |
| Read pointer | `context.input.pointerPosition()` |
| Read gamepad stick | `context.input.gamepadAxis(SDL_GAMEPAD_AXIS_LEFTX)` |
| Draw a rectangle | `context.renderer.fillRect(rect, color);` |
| Draw a sprite | `context.renderer.drawTexture(*texture, destination);` |
| Draw one sheet frame | `context.renderer.drawTexture(*texture, destination, &source);` |
| Test point in rectangle | `rect.contains(point)` |
| Resolve static collision | `gb::collision::moveAndSlide(actor, movement, walls);` |
| Change scene | `context.scenes.requestReplace(std::make_unique<NextScene>());` |
| Pause with an overlay | `context.scenes.requestPush(std::make_unique<PauseScene>());` |
| Close overlay | `context.scenes.requestPop();` |

Check return values when loading assets or playing audio. A missing asset is
reported in the debug log and returns an empty pointer or `false`.

## Coordinates

Use `gb::Vec2` for a point or vector and `gb::Rect` for a position plus size.

```cpp
gb::Rect player{{100.0F, 80.0F}, {32.0F, 32.0F}};
gb::Vec2 velocity{150.0F, 0.0F};
player.position += velocity * fixedDeltaSeconds;
```

World objects should pass through a camera before drawing:

```cpp
gb::Rect screenPlayer = camera.worldToScreen(player);
context.renderer.drawTexture(*texture, screenPlayer);
```

UI is already in screen coordinates and should normally bypass the camera.

## Animation

```cpp
gb::AnimationClip run{{
    {{{0, 0}, {32, 32}}, 0.10F},
    {{{32, 0}, {32, 32}}, 0.10F},
    {{{64, 0}, {32, 32}}, 0.10F},
}};

animator.play(std::move(run));
animator.update(fixedDeltaSeconds);
const gb::AnimationFrame* frame = animator.currentFrame();
```

## Text and buttons

```cpp
label.setFont(font);
label.setText("Health: 100");
label.setColor({255, 255, 255, 255});
label.draw(context.renderer, {20, 20});

button.configure({{20, 60}, {180, 44}}, "PLAY", font);
if (button.update(context.input)) {
    // One click or touch release inside the button.
}
button.draw(context.renderer);
```

## Ownership rules

- Store a scene in `std::unique_ptr` and move it into the scene manager.
- Store loaded textures and fonts as `std::shared_ptr`.
- Store small values such as vectors, rectangles, colors, clips, and animators
  directly by value.
- Do not call SDL destroy functions for engine wrapper objects; their
  destructors do that.
- Do not retain `EngineContext`; use the reference supplied to each scene hook.
