# Tutorial: create a game with GlitchBong Engine

The sandbox is the first example game and the best starting template. Keep the
engine and each game separate at the CMake-target level even when they share one
repository.

## 1. Create the game target

Make this structure:

```text
games/
  MyGame/
    CMakeLists.txt
    src/
      main.cpp
      GameScene.hpp
      GameScene.cpp
```

`games/MyGame/CMakeLists.txt`:

```cmake
if(ANDROID)
    add_library(MyGame SHARED src/main.cpp src/GameScene.cpp)
else()
    add_executable(MyGame src/main.cpp src/GameScene.cpp)
endif()

target_link_libraries(MyGame PRIVATE GlitchBong::Engine)
target_compile_features(MyGame PRIVATE cxx_std_20)

if(EMSCRIPTEN)
    set_target_properties(MyGame PROPERTIES SUFFIX ".html")
    target_link_options(MyGame PRIVATE
        "SHELL:--preload-file ${PROJECT_SOURCE_DIR}/assets@/assets"
        "SHELL:-sALLOW_MEMORY_GROWTH=1"
        "SHELL:-sMIN_WEBGL_VERSION=2"
        "SHELL:-sMAX_WEBGL_VERSION=2")
elseif(NOT ANDROID)
    add_custom_command(TARGET MyGame POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
                "${PROJECT_SOURCE_DIR}/assets"
                "$<TARGET_FILE_DIR:MyGame>/assets")
endif()
```

Add this line near the sandbox entry in the repository's root `CMakeLists.txt`:

```cmake
add_subdirectory(games/MyGame)
```

For Android, the package expects its native entry library to be named `main`.
Start by replacing the sandbox target rather than packaging two games in one
APK; the Android guide can later be generalized into one host per game.

## 2. Define the first scene

```cpp
#pragma once

#include <glitchbong/Engine.hpp>

class GameScene final : public gb::Scene {
public:
    void onEnter(gb::EngineContext& context) override;
    void fixedUpdate(gb::EngineContext& context, float dt) override;
    void render(gb::EngineContext& context, float alpha) override;

private:
    gb::Rect player_{{100.0F, 100.0F}, {32.0F, 32.0F}};
    std::shared_ptr<gb::Texture> playerTexture_{};
};
```

Load long-lived assets once in `onEnter`, update rules in `fixedUpdate`, and draw
the current state in `render`:

```cpp
void GameScene::onEnter(gb::EngineContext& context) {
    playerTexture_ = context.assets.loadTexture("sprites/player.png");
}

void GameScene::fixedUpdate(gb::EngineContext& context, float dt) {
    gb::Vec2 direction{};
    direction.x += context.input.isDown(SDL_SCANCODE_D) ? 1.0F : 0.0F;
    direction.x -= context.input.isDown(SDL_SCANCODE_A) ? 1.0F : 0.0F;
    direction.y += context.input.isDown(SDL_SCANCODE_S) ? 1.0F : 0.0F;
    direction.y -= context.input.isDown(SDL_SCANCODE_W) ? 1.0F : 0.0F;

    if (direction.lengthSquared() > 1.0F) {
        direction = direction.normalized();
    }
    player_.position += direction * (180.0F * dt);
}

void GameScene::render(gb::EngineContext& context, float) {
    if (playerTexture_) {
        context.renderer.drawTexture(*playerTexture_, player_);
    }
}
```

## 3. Start the application

Use SDL's portable main-callback entry points as the sandbox does. The simplest
and safest method is to copy `sandbox/src/main.cpp`, replace `SandboxScene` with
`GameScene`, and change the configuration title. Keeping this entry style is
important because browsers and mobile systems own the outer application loop.

## 4. Add game assets

Place files under repository `assets/` and refer to them with forward-slash,
asset-relative paths:

```text
assets/sprites/player.png
assets/audio/laser.wav
assets/fonts/ui.ttf
```

Never hard-code an absolute Windows path. `AssetPath` translates the same
relative name for Windows, Android, and Emscripten.

## 5. Grow the roguelike in playable milestones

1. Player movement, camera, one room, and walls.
2. Aim and shoot; pool bullets instead of allocating every shot.
3. One enemy with chase, health, hurt, and death animation states.
4. Room transitions and a deterministic random seed.
5. HUD, pause, title, settings, and game-over scenes.
6. Effects, music, particles, screen shake, and controller/touch polish.
7. Save data, content pipeline, profiling, and release packaging.

Build and test after every milestone on Windows. Build Android and web regularly
so platform assumptions do not accumulate until the end.
