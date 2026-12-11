#pragma once
#include <chrono>

namespace engine {

class Timer {
public:
    Timer() { reset(); }

    void reset() { m_start = Clock::now(); }

    // Seconds since construction / last reset
    float elapsed() const {
        return std::chrono::duration<float>(Clock::now() - m_start).count();
    }

    // Seconds since last tick(), then updates the reference
    float tick() {
        auto now = Clock::now();
        float dt = std::chrono::duration<float>(now - m_start).count();
        m_start = now;
        return dt;
    }

private:
    using Clock = std::chrono::steady_clock;
    Clock::time_point m_start;
};

} // namespace engine
