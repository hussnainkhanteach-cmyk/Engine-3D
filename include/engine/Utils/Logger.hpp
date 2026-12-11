#pragma once
#include <string>
#include <sstream>
#include <utility>

namespace engine {

enum class LogLevel { Debug, Info, Warn, Error };

class Logger {
public:
    static Logger& instance();

    void setLevel(LogLevel level) { m_level = level; }
    LogLevel level() const { return m_level; }

    void log(LogLevel level, const std::string& msg);

    template <typename... Args>
    void logf(LogLevel level, Args&&... args) {
        std::ostringstream oss;
        (oss << ... << std::forward<Args>(args));
        log(level, oss.str());
    }

private:
    Logger() = default;
    LogLevel m_level = LogLevel::Info;
};

#define LOG_DEBUG(...) ::engine::Logger::instance().logf(::engine::LogLevel::Debug, __VA_ARGS__)
#define LOG_INFO(...)  ::engine::Logger::instance().logf(::engine::LogLevel::Info,  __VA_ARGS__)
#define LOG_WARN(...)  ::engine::Logger::instance().logf(::engine::LogLevel::Warn,  __VA_ARGS__)
#define LOG_ERROR(...) ::engine::Logger::instance().logf(::engine::LogLevel::Error, __VA_ARGS__)

} // namespace engine
