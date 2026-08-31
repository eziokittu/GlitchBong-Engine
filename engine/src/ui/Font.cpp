#include "glitchbong/ui/Font.hpp"

#include "glitchbong/debug/Log.hpp"

#include <SDL3/SDL_error.h>
#include <SDL3_ttf/SDL_ttf.h>

#include <string>

namespace gb {

Font::~Font() { reset(); }

bool Font::load(const std::string_view path, const float pointSize) {
    reset();
    const std::string ownedPath{path};
    font_ = TTF_OpenFont(ownedPath.c_str(), pointSize);
    if (font_ == nullptr) {
        log::error("Could not load font '{}': {}", ownedPath, SDL_GetError());
        return false;
    }
    return true;
}

void Font::reset() noexcept {
    if (font_ != nullptr) {
        TTF_CloseFont(font_);
        font_ = nullptr;
    }
}

float Font::lineHeight() const noexcept {
    return font_ != nullptr ? static_cast<float>(TTF_GetFontHeight(font_)) : 0.0F;
}

} // namespace gb
