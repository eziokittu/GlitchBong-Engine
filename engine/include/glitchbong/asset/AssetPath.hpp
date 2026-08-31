#pragma once

#include <string>
#include <string_view>

namespace gb {

class AssetPath final {
public:
    // Resolve a path relative to the game's assets directory on desktop,
    // Android's packaged asset root, or Emscripten's virtual filesystem.
    [[nodiscard]] static std::string resolve(std::string_view relativePath);
};

} // namespace gb

