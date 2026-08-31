#pragma once

#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

struct MIX_Audio;
struct MIX_Mixer;
struct MIX_Track;

namespace gb {

class AudioSystem final {
public:
    AudioSystem() = default;
    ~AudioSystem();

    AudioSystem(const AudioSystem&) = delete;
    AudioSystem& operator=(const AudioSystem&) = delete;

    [[nodiscard]] bool initialize(int trackCount = 24);
    void shutdown() noexcept;

    [[nodiscard]] bool load(
        std::string name, std::string_view assetPath, bool predecode = true);
    [[nodiscard]] bool createTone(
        std::string name, float frequencyHz, float durationSeconds);
    [[nodiscard]] bool play(
        std::string_view name, int loops = 0, float gain = 1.0F);
    void stopAll(int fadeMilliseconds = 0) noexcept;

    [[nodiscard]] bool available() const noexcept { return mixer_ != nullptr; }

private:
    MIX_Mixer* mixer_ = nullptr;
    std::vector<MIX_Track*> tracks_{};
    std::unordered_map<std::string, MIX_Audio*> audio_{};
    bool mixerInitialized_ = false;
};

} // namespace gb
