#pragma once

#include "glitchbong/math/Vec2.hpp"
#include "glitchbong/render/Color.hpp"

#include <memory>
#include <string>
#include <string_view>

struct SDL_Texture;

namespace gb {

class Font;
class Renderer;

class TextLabel final {
public:
    TextLabel() = default;
    ~TextLabel();

    TextLabel(const TextLabel&) = delete;
    TextLabel& operator=(const TextLabel&) = delete;

    void setFont(std::shared_ptr<Font> font);
    void setText(std::string text);
    void setColor(Color color);
    void prepare(Renderer& renderer);
    void draw(Renderer& renderer, Vec2 position);
    void reset() noexcept;

    [[nodiscard]] const std::string& text() const noexcept { return text_; }
    [[nodiscard]] Vec2 size() const noexcept { return size_; }

private:
    void rebuild(Renderer& renderer);

    std::shared_ptr<Font> font_{};
    std::string text_{};
    Color color_{};
    SDL_Texture* texture_ = nullptr;
    Vec2 size_{};
    bool dirty_ = true;
};

} // namespace gb
