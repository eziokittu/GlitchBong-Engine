#pragma once

#include "glitchbong/scene/Scene.hpp"

#include <memory>
#include <vector>

namespace gb {

struct EngineContext;

class SceneManager final {
public:
    void setInitial(std::unique_ptr<Scene> scene, EngineContext& context);
    void requestPush(std::unique_ptr<Scene> scene);
    void requestPop();
    void requestReplace(std::unique_ptr<Scene> scene);

    void handleEvent(EngineContext& context, const SDL_Event& event);
    void fixedUpdate(EngineContext& context, float fixedDeltaSeconds);
    void render(EngineContext& context, float interpolation);
    void applyPending(EngineContext& context);
    void clear(EngineContext& context) noexcept;

    [[nodiscard]] Scene* active() noexcept;
    [[nodiscard]] std::size_t size() const noexcept { return stack_.size(); }

private:
    enum class Operation { none, push, pop, replace };

    std::vector<std::unique_ptr<Scene>> stack_{};
    std::unique_ptr<Scene> pendingScene_{};
    Operation pendingOperation_ = Operation::none;
};

} // namespace gb

