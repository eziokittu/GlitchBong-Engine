#pragma once

#include <string_view>

struct TTF_Font;

namespace gb {

class Font final {
public:
    Font() = default;
    ~Font();

    Font(const Font&) = delete;
    Font& operator=(const Font&) = delete;

    [[nodiscard]] bool load(std::string_view path, float pointSize);
    void reset() noexcept;

    [[nodiscard]] TTF_Font* native() const noexcept { return font_; }
    [[nodiscard]] float lineHeight() const noexcept;
    [[nodiscard]] bool valid() const noexcept { return font_ != nullptr; }

private:
    TTF_Font* font_ = nullptr;
};

} // namespace gb

