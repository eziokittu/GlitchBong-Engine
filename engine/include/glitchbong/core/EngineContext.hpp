#pragma once

namespace gb {

class AssetManager;
class AudioSystem;
class Input;
class Renderer;
class SceneManager;

struct EngineContext {
    Renderer& renderer;
    Input& input;
    AssetManager& assets;
    AudioSystem& audio;
    SceneManager& scenes;
};

} // namespace gb

