#include "glitchbong/render/Renderer.hpp"

#include "glitchbong/debug/Log.hpp"
#include "glitchbong/render/Texture.hpp"

#include <SDL3/SDL.h>

namespace gb {

Renderer::~Renderer() { shutdown(); }

bool Renderer::initialize(const char* title, const int width, const int height) {
    constexpr SDL_WindowFlags windowFlags = SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIGH_PIXEL_DENSITY;
    if (!SDL_CreateWindowAndRenderer(title, width, height, windowFlags, &window_, &renderer_)) {
        log::error("Could not create the SDL window and renderer: {}", SDL_GetError());
        return false;
    }

    if (!SDL_SetRenderLogicalPresentation(
            renderer_, width, height, SDL_LOGICAL_PRESENTATION_LETTERBOX)) {
        log::error("Could not configure logical rendering: {}", SDL_GetError());
        return false;
    }

    if (!SDL_SetRenderVSync(renderer_, 1)) {
        log::warn("VSync is unavailable: {}", SDL_GetError());
    }

    log::info("SDL renderer: {}", SDL_GetRendererName(renderer_));
    return true;
}

void Renderer::shutdown() noexcept {
    if (renderer_ != nullptr) {
        SDL_DestroyRenderer(renderer_);
        renderer_ = nullptr;
    }
    if (window_ != nullptr) {
        SDL_DestroyWindow(window_);
        window_ = nullptr;
    }
}

void Renderer::beginFrame(const Color clearColor) {
    setColor(clearColor);
    SDL_RenderClear(renderer_);
}

void Renderer::endFrame() { SDL_RenderPresent(renderer_); }

void Renderer::fillRect(const Rect& rectangle, const Color color) {
    setColor(color);
    const SDL_FRect sdlRectangle{
        rectangle.position.x, rectangle.position.y, rectangle.size.x, rectangle.size.y};
    SDL_RenderFillRect(renderer_, &sdlRectangle);
}

void Renderer::drawRect(const Rect& rectangle, const Color color) {
    setColor(color);
    const SDL_FRect sdlRectangle{
        rectangle.position.x, rectangle.position.y, rectangle.size.x, rectangle.size.y};
    SDL_RenderRect(renderer_, &sdlRectangle);
}

void Renderer::drawTexture(
    const Texture& texture,
    const Rect& destination,
    const Rect* source,
    const float rotationDegrees,
    const Color tint) {
    if (!texture.valid()) {
        return;
    }

    SDL_SetTextureColorMod(texture.native(), tint.red, tint.green, tint.blue);
    SDL_SetTextureAlphaMod(texture.native(), tint.alpha);
    const SDL_FRect destinationRect{
        destination.position.x, destination.position.y, destination.size.x, destination.size.y};
    SDL_FRect sourceRect{};
    const SDL_FRect* sourcePointer = nullptr;
    if (source != nullptr) {
        sourceRect = {source->position.x, source->position.y, source->size.x, source->size.y};
        sourcePointer = &sourceRect;
    }
    SDL_RenderTextureRotated(renderer_, texture.native(), sourcePointer, &destinationRect,
                             static_cast<double>(rotationDegrees), nullptr, SDL_FLIP_NONE);
}

void Renderer::setColor(const Color color) {
    SDL_SetRenderDrawColor(renderer_, color.red, color.green, color.blue, color.alpha);
}

} // namespace gb
