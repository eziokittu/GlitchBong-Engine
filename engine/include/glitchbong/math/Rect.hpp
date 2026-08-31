#pragma once

#include "glitchbong/math/Vec2.hpp"

namespace gb {

struct Rect {
    Vec2 position{};
    Vec2 size{};

    [[nodiscard]] constexpr float left() const noexcept { return position.x; }
    [[nodiscard]] constexpr float right() const noexcept { return position.x + size.x; }
    [[nodiscard]] constexpr float top() const noexcept { return position.y; }
    [[nodiscard]] constexpr float bottom() const noexcept { return position.y + size.y; }
    [[nodiscard]] constexpr Vec2 center() const noexcept {
        return {position.x + size.x * 0.5F, position.y + size.y * 0.5F};
    }
    [[nodiscard]] constexpr bool contains(const Vec2 point) const noexcept {
        return point.x >= left() && point.x <= right() && point.y >= top() &&
               point.y <= bottom();
    }
};

} // namespace gb
