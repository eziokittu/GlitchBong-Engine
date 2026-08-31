#include "glitchbong/core/Application.hpp"

#include "glitchbong/core/EngineContext.hpp"
#include "glitchbong/debug/Log.hpp"

#include <SDL3/SDL.h>

#include <algorithm>
#include <utility>

namespace gb {

Application::~Application() {
    if (sdlInitialized_) {
        EngineContext context{renderer_, input_, assets_, audio_, scenes_};
        scenes_.clear(context);
    }
    assets_.shutdown();
    audio_.shutdown();
    renderer_.shutdown();
    if (sdlInitialized_) {
        SDL_Quit();
    }
}

bool Application::initialize(ApplicationConfig config, std::unique_ptr<Scene> firstScene) {
    config_ = config;

    if (!SDL_SetAppMetadata(config_.title, "0.1.0", "com.glitchbong.engine.sandbox")) {
        log::warn("Could not set application metadata: {}", SDL_GetError());
    }

    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMEPAD | SDL_INIT_AUDIO)) {
        log::error("Could not initialize SDL: {}", SDL_GetError());
        return false;
    }
    sdlInitialized_ = true;

    if (!renderer_.initialize(config_.title, config_.logicalWidth, config_.logicalHeight)) {
        return false;
    }

    if (!assets_.initialize(renderer_)) {
        return false;
    }
    static_cast<void>(audio_.initialize(config_.audioTracks));

    EngineContext context{renderer_, input_, assets_, audio_, scenes_};
    scenes_.setInitial(std::move(firstScene), context);

    previousTick_ = SDL_GetTicksNS();
    log::info("{} started with a {}x{} logical canvas", config_.title, config_.logicalWidth,
              config_.logicalHeight);
    return true;
}

SDL_AppResult Application::handleEvent(const SDL_Event& event) {
    if (event.type == SDL_EVENT_QUIT ||
        (event.type == SDL_EVENT_KEY_DOWN && event.key.scancode == SDL_SCANCODE_ESCAPE)) {
        return SDL_APP_SUCCESS;
    }

    SDL_Event adjustedEvent = event;
    if (!SDL_ConvertEventToRenderCoordinates(renderer_.nativeRenderer(), &adjustedEvent)) {
        adjustedEvent = event;
    }
    input_.processEvent(adjustedEvent);
    EngineContext context{renderer_, input_, assets_, audio_, scenes_};
    scenes_.handleEvent(context, adjustedEvent);
    return SDL_APP_CONTINUE;
}

SDL_AppResult Application::iterate() {
    const std::uint64_t now = SDL_GetTicksNS();
    const double elapsed = static_cast<double>(now - previousTick_) / 1'000'000'000.0;
    previousTick_ = now;

    // A debugger pause should not cause hundreds of catch-up updates.
    accumulator_ += std::min(elapsed, 0.25);
    const double fixedDelta = 1.0 / static_cast<double>(config_.fixedUpdateRate);

    bool consumedInputTransitions = false;
    while (accumulator_ >= fixedDelta) {
        EngineContext context{renderer_, input_, assets_, audio_, scenes_};
        scenes_.fixedUpdate(context, static_cast<float>(fixedDelta));
        // A press/release belongs to one simulation step, not one render frame.
        // If no update runs yet, retain it until the next callback.
        if (!consumedInputTransitions) {
            input_.consumeTransitions();
            consumedInputTransitions = true;
        }
        accumulator_ -= fixedDelta;
    }

    renderer_.beginFrame();
    EngineContext context{renderer_, input_, assets_, audio_, scenes_};
    scenes_.render(context, static_cast<float>(accumulator_ / fixedDelta));
    renderer_.endFrame();

    return SDL_APP_CONTINUE;
}

} // namespace gb
