#pragma once

#include <memory>
#include <string>
#include <string_view>
#include <unordered_map>

namespace gb {

class Font;
class Renderer;
class Texture;

class AssetManager final {
public:
    AssetManager() = default;
    ~AssetManager();

    AssetManager(const AssetManager&) = delete;
    AssetManager& operator=(const AssetManager&) = delete;

    [[nodiscard]] bool initialize(Renderer& renderer);
    void shutdown() noexcept;

    [[nodiscard]] std::shared_ptr<Texture> loadTexture(std::string_view relativePath);
    [[nodiscard]] std::shared_ptr<Font> loadFont(
        std::string_view relativePath, float pointSize);
    void clearUnused();

private:
    Renderer* renderer_ = nullptr;
    std::unordered_map<std::string, std::weak_ptr<Texture>> textures_{};
    std::unordered_map<std::string, std::weak_ptr<Font>> fonts_{};
    bool ttfInitialized_ = false;
};

} // namespace gb

