#pragma once

#include "glitchbong/math/Rect.hpp"

#include <algorithm>

namespace gb {

class Camera2D final {
public:
    void setPosition(const Vec2 position) noexcept { position_ = position; }
    void setZoom(const float zoom) noexcept { zoom_ = std::max(zoom, 0.01F); }

    [[nodiscard]] Vec2 position() const noexcept { return position_; }
    [[nodiscard]] float zoom() const noexcept { return zoom_; }

    [[nodiscard]] Vec2 worldToScreen(const Vec2 world) const noexcept {
        return {(world.x - position_.x) * zoom_, (world.y - position_.y) * zoom_};
    }

    [[nodiscard]] Rect worldToScreen(const Rect& world) const noexcept {
        return {worldToScreen(world.position), world.size * zoom_};
    }

private:
    Vec2 position_{};
    float zoom_ = 1.0F;
};

} // namespace gb

