#include "engine/Audio.hpp"
#include "engine/Utils/Logger.hpp"

namespace engine {

Audio& Audio::instance() {
    static Audio audio;
    return audio;
}

bool Audio::loadSound(const std::string& name, const std::string& path) {
    if (name.empty() || path.empty()) {
        LOG_ERROR("Audio::loadSound: empty name or path");
        return false;
    }
    m_sounds[name] = path;
    LOG_DEBUG("Audio registered: '", name, "' -> ", path);
    return true;
}

void Audio::play(const std::string& name, bool loop) {
    (void)loop;
    auto it = m_sounds.find(name);
    if (it == m_sounds.end()) {
        LOG_WARN("Audio::play: sound '", name, "' not loaded");
        return;
    }
    // Mixer backend would start playback here.
    LOG_DEBUG("Audio play: '", name, "'");
}

void Audio::stop(const std::string& name) {
    LOG_DEBUG("Audio stop: '", name, "'");
}

void Audio::stopAll() {
    LOG_DEBUG("Audio stop all");
}

void Audio::setMasterVolume(float volume) {
    m_volume = volume < 0.0f ? 0.0f : (volume > 1.0f ? 1.0f : volume);
}

} // namespace engine
