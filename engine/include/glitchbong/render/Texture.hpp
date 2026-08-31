#pragma once

#include "glitchbong/math/Vec2.hpp"

#include <string_view>

struct SDL_Texture;

namespace gb {

class Renderer;

class Texture final {
public:
    Texture() = default;
    ~Texture();

    Texture(const Texture&) = delete;
    Texture& operator=(const Texture&) = delete;

    [[nodiscard]] bool load(Renderer& renderer, std::string_view path);
    void reset() noexcept;

    [[nodiscard]] SDL_Texture* native() const noexcept { return texture_; }
    [[nodiscard]] Vec2 size() const noexcept { return size_; }
    [[nodiscard]] bool valid() const noexcept { return texture_ != nullptr; }

private:
    SDL_Texture* texture_ = nullptr;
    Vec2 size_{};
};

} // namespace gb

