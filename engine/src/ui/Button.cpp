#include "glitchbong/ui/Button.hpp"

#include "glitchbong/input/Input.hpp"
#include "glitchbong/render/Renderer.hpp"

#include <utility>

namespace gb {

void Button::configure(Rect bounds, std::string text, std::shared_ptr<Font> font) {
    bounds_ = bounds;
    label_.setFont(std::move(font));
    label_.setText(std::move(text));
    label_.setColor({235, 241, 248, 255});
}

bool Button::update(const Input& input) noexcept {
    hovered_ = bounds_.contains(input.pointerPosition());
    held_ = hovered_ && input.isPointerDown();
    return hovered_ && input.wasPointerReleased();
}

void Button::draw(Renderer& renderer) {
    renderer.fillRect(bounds_, held_ ? pressed_ : (hovered_ ? hover_ : normal_));
    renderer.drawRect(bounds_, {118, 140, 166, 255});

    label_.prepare(renderer);
    const Vec2 labelSize = label_.size();
    const Vec2 labelPosition{
        bounds_.position.x + (bounds_.size.x - labelSize.x) * 0.5F,
        bounds_.position.y + (bounds_.size.y - labelSize.y) * 0.5F,
    };
    label_.draw(renderer, labelPosition);
}

} // namespace gb
