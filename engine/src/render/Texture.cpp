#include "glitchbong/render/Texture.hpp"

#include "glitchbong/debug/Log.hpp"
#include "glitchbong/render/Renderer.hpp"

#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>

#include <string>

namespace gb {

Texture::~Texture() { reset(); }

bool Texture::load(Renderer& renderer, const std::string_view path) {
    reset();
    const std::string ownedPath{path};
    texture_ = IMG_LoadTexture(renderer.nativeRenderer(), ownedPath.c_str());
    if (texture_ == nullptr) {
        log::error("Could not load texture '{}': {}", ownedPath, SDL_GetError());
        return false;
    }

    SDL_GetTextureSize(texture_, &size_.x, &size_.y);
    return true;
}

void Texture::reset() noexcept {
    if (texture_ != nullptr) {
        SDL_DestroyTexture(texture_);
        texture_ = nullptr;
    }
    size_ = {};
}

} // namespace gb

