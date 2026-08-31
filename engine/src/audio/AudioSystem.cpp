#include "glitchbong/audio/AudioSystem.hpp"

#include "glitchbong/asset/AssetPath.hpp"
#include "glitchbong/debug/Log.hpp"

#include <SDL3/SDL.h>
#include <SDL3_mixer/SDL_mixer.h>

#include <algorithm>
#include <cmath>
#include <numbers>
#include <ranges>
#include <string>
#include <utility>

namespace gb {

AudioSystem::~AudioSystem() { shutdown(); }

bool AudioSystem::initialize(const int trackCount) {
    if (!MIX_Init()) {
        log::warn("Could not initialize SDL_mixer: {}", SDL_GetError());
        return false;
    }
    mixerInitialized_ = true;

    mixer_ = MIX_CreateMixerDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, nullptr);
    if (mixer_ == nullptr) {
        log::warn("No audio output is available: {}", SDL_GetError());
        shutdown();
        return false;
    }

    tracks_.reserve(static_cast<std::size_t>(std::max(trackCount, 1)));
    for (int index = 0; index < std::max(trackCount, 1); ++index) {
        if (MIX_Track* track = MIX_CreateTrack(mixer_); track != nullptr) {
            tracks_.push_back(track);
        }
    }

    log::info("Audio initialized with {} reusable tracks", tracks_.size());
    return !tracks_.empty();
}

void AudioSystem::shutdown() noexcept {
    for (MIX_Track* track : tracks_) {
        MIX_DestroyTrack(track);
    }
    tracks_.clear();

    for (auto& [name, audio] : audio_) {
        static_cast<void>(name);
        MIX_DestroyAudio(audio);
    }
    audio_.clear();

    if (mixer_ != nullptr) {
        MIX_DestroyMixer(mixer_);
        mixer_ = nullptr;
    }
    if (mixerInitialized_) {
        MIX_Quit();
        mixerInitialized_ = false;
    }
}

bool AudioSystem::load(
    std::string name, const std::string_view assetPath, const bool predecode) {
    if (mixer_ == nullptr) {
        return false;
    }
    const std::string path = AssetPath::resolve(assetPath);
    MIX_Audio* loaded = MIX_LoadAudio(mixer_, path.c_str(), predecode);
    if (loaded == nullptr) {
        log::error("Could not load audio '{}': {}", path, SDL_GetError());
        return false;
    }

    if (auto found = audio_.find(name); found != audio_.end()) {
        MIX_DestroyAudio(found->second);
        found->second = loaded;
    } else {
        audio_.emplace(std::move(name), loaded);
    }
    return true;
}

bool AudioSystem::createTone(
    std::string name, const float frequencyHz, const float durationSeconds) {
    if (mixer_ == nullptr || frequencyHz <= 0.0F || durationSeconds <= 0.0F) {
        return false;
    }

    constexpr int sampleRate = 48'000;
    const auto sampleCount = static_cast<std::size_t>(durationSeconds * sampleRate);
    std::vector<float> samples(sampleCount);
    for (std::size_t index = 0; index < sampleCount; ++index) {
        const float time = static_cast<float>(index) / static_cast<float>(sampleRate);
        const float remaining = 1.0F - static_cast<float>(index) / static_cast<float>(sampleCount);
        const float envelope = std::min(time * 80.0F, 1.0F) * std::min(remaining * 20.0F, 1.0F);
        samples[index] = std::sin(2.0F * std::numbers::pi_v<float> * frequencyHz * time) *
                         0.22F * envelope;
    }

    const SDL_AudioSpec spec{.format = SDL_AUDIO_F32, .channels = 1, .freq = sampleRate};
    MIX_Audio* tone = MIX_LoadRawAudio(
        mixer_, samples.data(), samples.size() * sizeof(float), &spec);
    if (tone == nullptr) {
        log::error("Could not create procedural tone: {}", SDL_GetError());
        return false;
    }

    if (auto found = audio_.find(name); found != audio_.end()) {
        MIX_DestroyAudio(found->second);
        found->second = tone;
    } else {
        audio_.emplace(std::move(name), tone);
    }
    return true;
}

bool AudioSystem::play(const std::string_view name, const int loops, const float gain) {
    const auto found = audio_.find(std::string{name});
    if (found == audio_.end()) {
        log::warn("Audio '{}' has not been loaded", name);
        return false;
    }

    const auto track = std::ranges::find_if(
        tracks_, [](MIX_Track* candidate) { return !MIX_TrackPlaying(candidate); });
    if (track == tracks_.end()) {
        log::warn("No free audio tracks are available for '{}'", name);
        return false;
    }

    if (!MIX_SetTrackAudio(*track, found->second) ||
        !MIX_SetTrackGain(*track, std::max(gain, 0.0F)) || !MIX_PlayTrack(*track, 0)) {
        log::error("Could not play audio '{}': {}", name, SDL_GetError());
        return false;
    }
    if (loops != 0 && !MIX_SetTrackLoops(*track, loops)) {
        log::warn("Could not set loop count for '{}': {}", name, SDL_GetError());
    }
    return true;
}

void AudioSystem::stopAll(const int fadeMilliseconds) noexcept {
    for (MIX_Track* track : tracks_) {
        MIX_StopTrack(track, fadeMilliseconds);
    }
}

} // namespace gb
