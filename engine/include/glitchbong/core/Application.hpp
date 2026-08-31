#pragma once

#include "glitchbong/asset/AssetManager.hpp"
#include "glitchbong/audio/AudioSystem.hpp"
#include "glitchbong/input/Input.hpp"
#include "glitchbong/render/Renderer.hpp"
#include "glitchbong/scene/SceneManager.hpp"

#include <SDL3/SDL_init.h>

#include <cstdint>
#include <memory>

union SDL_Event;

namespace gb {

class Scene;

struct ApplicationConfig {
    const char* title = "GlitchBong Engine";
    int logicalWidth = 960;
    int logicalHeight = 540;
    float fixedUpdateRate = 120.0F;
    int audioTracks = 24;
};

class Application final {
public:
    Application() = default;
    ~Application();

    Application(const Application&) = delete;
    Application& operator=(const Application&) = delete;

    [[nodiscard]] bool initialize(ApplicationConfig config, std::unique_ptr<Scene> firstScene);
    [[nodiscard]] SDL_AppResult handleEvent(const SDL_Event& event);
    [[nodiscard]] SDL_AppResult iterate();

private:
    ApplicationConfig config_{};
    Renderer renderer_{};
    Input input_{};
    AssetManager assets_{};
    AudioSystem audio_{};
    SceneManager scenes_{};
    std::uint64_t previousTick_ = 0;
    double accumulator_ = 0.0;
    bool sdlInitialized_ = false;
};

} // namespace gb
