#pragma once

#include "glitchbong/math/Rect.hpp"
#include "glitchbong/render/Color.hpp"

struct SDL_Renderer;
struct SDL_Texture;
struct SDL_Window;

namespace gb {

class Texture;

class Renderer final {
public:
    Renderer() = default;
    ~Renderer();

    Renderer(const Renderer&) = delete;
    Renderer& operator=(const Renderer&) = delete;

    [[nodiscard]] bool initialize(const char* title, int width, int height);
    void shutdown() noexcept;

    void beginFrame(Color clearColor = colors::background);
    void endFrame();
    void fillRect(const Rect& rectangle, Color color);
    void drawRect(const Rect& rectangle, Color color);
    void drawTexture(
        const Texture& texture,
        const Rect& destination,
        const Rect* source = nullptr,
        float rotationDegrees = 0.0F,
        Color tint = {});

    [[nodiscard]] SDL_Renderer* nativeRenderer() noexcept { return renderer_; }
    [[nodiscard]] SDL_Window* nativeWindow() noexcept { return window_; }

private:
    void setColor(Color color);

    SDL_Window* window_ = nullptr;
    SDL_Renderer* renderer_ = nullptr;
};

} // namespace gb
