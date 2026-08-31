#pragma once

#include <cmath>

namespace gb {

struct Vec2 {
    float x = 0.0F;
    float y = 0.0F;

    [[nodiscard]] float lengthSquared() const noexcept { return x * x + y * y; }

    [[nodiscard]] Vec2 normalized() const noexcept {
        const float length = std::sqrt(lengthSquared());
        return length > 0.0F ? Vec2{x / length, y / length} : Vec2{};
    }

    constexpr Vec2& operator+=(const Vec2 other) noexcept {
        x += other.x;
        y += other.y;
        return *this;
    }
};

[[nodiscard]] constexpr Vec2 operator+(Vec2 left, const Vec2 right) noexcept {
    left += right;
    return left;
}

[[nodiscard]] constexpr Vec2 operator*(const Vec2 value, const float scalar) noexcept {
    return {value.x * scalar, value.y * scalar};
}

} // namespace gb

