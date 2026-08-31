#pragma once

#include <glitchbong/Engine.hpp>

#include <array>

class SandboxScene final : public gb::Scene {
public:
    void onEnter(gb::EngineContext& context) override;
    void handleEvent(gb::EngineContext& context, const SDL_Event& event) override;
    void fixedUpdate(gb::EngineContext& context, float fixedDeltaSeconds) override;
    void render(gb::EngineContext& context, float interpolation) override;

private:
    gb::Rect player_{{120.0F, 120.0F}, {40.0F, 40.0F}};
    std::array<gb::Rect, 7> walls_{
        gb::Rect{{0.0F, 0.0F}, {1'200.0F, 24.0F}},
        gb::Rect{{0.0F, 696.0F}, {1'200.0F, 24.0F}},
        gb::Rect{{0.0F, 24.0F}, {24.0F, 672.0F}},
        gb::Rect{{1'176.0F, 24.0F}, {24.0F, 672.0F}},
        gb::Rect{{390.0F, 180.0F}, {180.0F, 180.0F}},
        gb::Rect{{760.0F, 90.0F}, {80.0F, 250.0F}},
        gb::Rect{{690.0F, 500.0F}, {250.0F, 64.0F}},
    };
    std::shared_ptr<gb::Texture> playerTexture_{};
    std::shared_ptr<gb::Font> font_{};
    gb::Animator animator_{};
    gb::Camera2D camera_{};
    gb::TextLabel title_{};
    gb::TextLabel help_{};
    gb::Button debugButton_{};
    bool showDebug_ = true;
    bool moving_ = false;
};
