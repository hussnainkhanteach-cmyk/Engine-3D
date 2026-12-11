#pragma once
#include <string>
#include <unordered_map>

namespace engine {

// Minimal audio facade. Swap in SDL2_mixer / OpenAL later.
class Audio {
public:
    static Audio& instance();

    bool loadSound(const std::string& name, const std::string& path);
    void play(const std::string& name, bool loop = false);
    void stop(const std::string& name);
    void stopAll();

    void setMasterVolume(float volume); // 0.0 .. 1.0
    float masterVolume() const { return m_volume; }

    size_t loadedCount() const { return m_sounds.size(); }

private:
    Audio() = default;
    float m_volume = 1.0f;
    std::unordered_map<std::string, std::string> m_sounds; // name -> path (stub)
};

} // namespace engine
