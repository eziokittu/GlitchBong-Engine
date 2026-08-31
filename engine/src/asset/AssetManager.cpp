#include "glitchbong/asset/AssetManager.hpp"

#include "glitchbong/asset/AssetPath.hpp"
#include "glitchbong/debug/Log.hpp"
#include "glitchbong/render/Renderer.hpp"
#include "glitchbong/render/Texture.hpp"
#include "glitchbong/ui/Font.hpp"

#include <SDL3/SDL_error.h>
#include <SDL3_ttf/SDL_ttf.h>

#include <format>

namespace gb {

AssetManager::~AssetManager() { shutdown(); }

bool AssetManager::initialize(Renderer& renderer) {
    renderer_ = &renderer;
    if (!TTF_Init()) {
        log::error("Could not initialize SDL_ttf: {}", SDL_GetError());
        renderer_ = nullptr;
        return false;
    }
    ttfInitialized_ = true;
    return true;
}

void AssetManager::shutdown() noexcept {
    textures_.clear();
    fonts_.clear();
    if (ttfInitialized_) {
        TTF_Quit();
        ttfInitialized_ = false;
    }
    renderer_ = nullptr;
}

std::shared_ptr<Texture> AssetManager::loadTexture(const std::string_view relativePath) {
    const std::string key{relativePath};
    if (const auto found = textures_.find(key); found != textures_.end()) {
        if (auto existing = found->second.lock()) {
            return existing;
        }
    }

    if (renderer_ == nullptr) {
        log::error("AssetManager must be initialized before loading textures");
        return {};
    }

    auto texture = std::make_shared<Texture>();
    if (!texture->load(*renderer_, AssetPath::resolve(relativePath))) {
        return {};
    }
    textures_[key] = texture;
    return texture;
}

std::shared_ptr<Font> AssetManager::loadFont(
    const std::string_view relativePath, const float pointSize) {
    const std::string key = std::format("{}@{}", relativePath, pointSize);
    if (const auto found = fonts_.find(key); found != fonts_.end()) {
        if (auto existing = found->second.lock()) {
            return existing;
        }
    }

    if (!ttfInitialized_) {
        log::error("AssetManager must be initialized before loading fonts");
        return {};
    }

    auto font = std::make_shared<Font>();
    if (!font->load(AssetPath::resolve(relativePath), pointSize)) {
        return {};
    }
    fonts_[key] = font;
    return font;
}

void AssetManager::clearUnused() {
    std::erase_if(textures_, [](const auto& item) { return item.second.expired(); });
    std::erase_if(fonts_, [](const auto& item) { return item.second.expired(); });
}

} // namespace gb

