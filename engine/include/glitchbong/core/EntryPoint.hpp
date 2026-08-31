#pragma once

#include "glitchbong/core/Application.hpp"
#include "glitchbong/scene/Scene.hpp"

#include <memory>

namespace gb {

struct GameBootstrap {
    ApplicationConfig config{};
    std::unique_ptr<Scene> initialScene{};
};

// Each game provides this factory. The engine owns the returned scene.
[[nodiscard]] GameBootstrap createGame();

} // namespace gb

