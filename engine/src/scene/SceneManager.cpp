#include "glitchbong/scene/SceneManager.hpp"

#include "glitchbong/core/EngineContext.hpp"

#include <utility>

namespace gb {

void SceneManager::setInitial(std::unique_ptr<Scene> scene, EngineContext& context) {
    clear(context);
    if (scene) {
        stack_.push_back(std::move(scene));
        stack_.back()->onEnter(context);
    }
}

void SceneManager::requestPush(std::unique_ptr<Scene> scene) {
    pendingScene_ = std::move(scene);
    pendingOperation_ = Operation::push;
}

void SceneManager::requestPop() {
    pendingScene_.reset();
    pendingOperation_ = Operation::pop;
}

void SceneManager::requestReplace(std::unique_ptr<Scene> scene) {
    pendingScene_ = std::move(scene);
    pendingOperation_ = Operation::replace;
}

void SceneManager::handleEvent(EngineContext& context, const SDL_Event& event) {
    if (Scene* scene = active()) {
        scene->handleEvent(context, event);
    }
    applyPending(context);
}

void SceneManager::fixedUpdate(EngineContext& context, const float fixedDeltaSeconds) {
    if (Scene* scene = active()) {
        scene->fixedUpdate(context, fixedDeltaSeconds);
    }
    applyPending(context);
}

void SceneManager::render(EngineContext& context, const float interpolation) {
    if (Scene* scene = active()) {
        scene->render(context, interpolation);
    }
}

void SceneManager::applyPending(EngineContext& context) {
    switch (pendingOperation_) {
    case Operation::push:
        if (pendingScene_) {
            if (Scene* scene = active()) {
                scene->onPause(context);
            }
            stack_.push_back(std::move(pendingScene_));
            stack_.back()->onEnter(context);
        }
        break;
    case Operation::pop:
        if (!stack_.empty()) {
            stack_.back()->onExit(context);
            stack_.pop_back();
            if (Scene* scene = active()) {
                scene->onResume(context);
            }
        }
        break;
    case Operation::replace:
        if (!stack_.empty()) {
            stack_.back()->onExit(context);
            stack_.pop_back();
        }
        if (pendingScene_) {
            stack_.push_back(std::move(pendingScene_));
            stack_.back()->onEnter(context);
        }
        break;
    case Operation::none:
        break;
    }

    pendingOperation_ = Operation::none;
    pendingScene_.reset();
}

void SceneManager::clear(EngineContext& context) noexcept {
    pendingScene_.reset();
    pendingOperation_ = Operation::none;
    while (!stack_.empty()) {
        stack_.back()->onExit(context);
        stack_.pop_back();
    }
}

Scene* SceneManager::active() noexcept {
    return stack_.empty() ? nullptr : stack_.back().get();
}

} // namespace gb

