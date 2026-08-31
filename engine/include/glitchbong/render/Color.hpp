#pragma once

#include <cstdint>

namespace gb {

struct Color {
    std::uint8_t red = 255;
    std::uint8_t green = 255;
    std::uint8_t blue = 255;
    std::uint8_t alpha = 255;
};

namespace colors {
inline constexpr Color background{13, 17, 23, 255};
inline constexpr Color player{98, 210, 162, 255};
inline constexpr Color obstacle{54, 63, 77, 255};
inline constexpr Color debug{255, 103, 125, 255};
} // namespace colors

} // namespace gb

