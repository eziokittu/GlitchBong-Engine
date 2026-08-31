#pragma once

#include "glitchbong/math/Rect.hpp"
#include "glitchbong/render/Color.hpp"
#include "glitchbong/ui/TextLabel.hpp"

#include <memory>
#include <string>

namespace gb {

class Font;
class Input;
class Renderer;

class Button final {
public:
    void configure(Rect bounds, std::string text, std::shared_ptr<Font> font);
    [[nodiscard]] bool update(const Input& input) noexcept;
    void draw(Renderer& renderer);

    [[nodiscard]] const Rect& bounds() const noexcept { return bounds_; }
    [[nodiscard]] bool hovered() const noexcept { return hovered_; }

private:
    Rect bounds_{};
    TextLabel label_{};
    Color normal_{38, 48, 64, 255};
    Color hover_{59, 76, 99, 255};
    Color pressed_{98, 210, 162, 255};
    bool hovered_ = false;
    bool held_ = false;
};

} // namespace gb

