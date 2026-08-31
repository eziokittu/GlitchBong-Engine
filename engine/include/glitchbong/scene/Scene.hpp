#pragma once

union SDL_Event;

namespace gb {

struct EngineContext;

class Scene {
public:
    virtual ~Scene() = default;

    virtual void onEnter(EngineContext&) {}
    virtual void onPause(EngineContext&) {}
    virtual void onResume(EngineContext&) {}
    virtual void onExit(EngineContext&) {}
    virtual void handleEvent(EngineContext&, const SDL_Event&) {}
    virtual void fixedUpdate(EngineContext& context, float fixedDeltaSeconds) = 0;
    virtual void render(EngineContext& context, float interpolation) = 0;
};

} // namespace gb
