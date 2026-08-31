#include "glitchbong/ui/TextLabel.hpp"

#include "glitchbong/debug/Log.hpp"
#include "glitchbong/render/Renderer.hpp"
#include "glitchbong/ui/Font.hpp"

#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>

namespace gb {

TextLabel::~TextLabel() { reset(); }

void TextLabel::setFont(std::shared_ptr<Font> font) {
    if (font_ != font) {
        font_ = std::move(font);
        dirty_ = true;
    }
}

void TextLabel::setText(std::string text) {
    if (text_ != text) {
        text_ = std::move(text);
        dirty_ = true;
    }
}

void TextLabel::setColor(const Color color) {
    if (color_.red != color.red || color_.green != color.green || color_.blue != color.blue ||
        color_.alpha != color.alpha) {
        color_ = color;
        dirty_ = true;
    }
}

void TextLabel::prepare(Renderer& renderer) {
    if (dirty_) {
        rebuild(renderer);
    }
}

void TextLabel::draw(Renderer& renderer, const Vec2 position) {
    prepare(renderer);
    if (texture_ == nullptr) {
        return;
    }

    const SDL_FRect destination{position.x, position.y, size_.x, size_.y};
    SDL_RenderTexture(renderer.nativeRenderer(), texture_, nullptr, &destination);
}

void TextLabel::reset() noexcept {
    if (texture_ != nullptr) {
        SDL_DestroyTexture(texture_);
        texture_ = nullptr;
    }
    size_ = {};
    dirty_ = true;
}

void TextLabel::rebuild(Renderer& renderer) {
    reset();
    dirty_ = false;
    if (!font_ || !font_->valid() || text_.empty()) {
        return;
    }

    const SDL_Color sdlColor{color_.red, color_.green, color_.blue, color_.alpha};
    SDL_Surface* surface = TTF_RenderText_Blended(font_->native(), text_.c_str(), 0, sdlColor);
    if (surface == nullptr) {
        log::error("Could not render text '{}': {}", text_, SDL_GetError());
        return;
    }

    texture_ = SDL_CreateTextureFromSurface(renderer.nativeRenderer(), surface);
    size_ = {static_cast<float>(surface->w), static_cast<float>(surface->h)};
    SDL_DestroySurface(surface);
    if (texture_ == nullptr) {
        log::error("Could not upload text '{}': {}", text_, SDL_GetError());
    }
}

} // namespace gb
