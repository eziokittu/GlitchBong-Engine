#pragma once

#include "glitchbong/math/Rect.hpp"

#include <span>

namespace gb::collision {

// Touching edges are not an overlap. This keeps objects resting beside a wall
// from being reported as penetrating it.
[[nodiscard]] constexpr bool overlaps(const Rect& first, const Rect& second) noexcept {
    return first.left() < second.right() && first.right() > second.left() &&
           first.top() < second.bottom() && first.bottom() > second.top();
}

inline void moveAndSlide(
    Rect& body, const Vec2 movement, const std::span<const Rect> obstacles) noexcept {
    body.position.x += movement.x;
    for (const Rect& obstacle : obstacles) {
        if (overlaps(body, obstacle)) {
            body.position.x =
                movement.x > 0.0F ? obstacle.left() - body.size.x : obstacle.right();
        }
    }

    body.position.y += movement.y;
    for (const Rect& obstacle : obstacles) {
        if (overlaps(body, obstacle)) {
            body.position.y =
                movement.y > 0.0F ? obstacle.top() - body.size.y : obstacle.bottom();
        }
    }
}

} // namespace gb::collision
