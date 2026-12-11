#include "engine/Utils/Logger.hpp"
#include <iostream>

namespace engine {

Logger& Logger::instance() {
    static Logger logger;
    return logger;
}

void Logger::log(LogLevel level, const std::string& msg) {
    if (level < m_level) return;

    const char* tag = "INFO";
    std::ostream* out = &std::cout;
    switch (level) {
        case LogLevel::Debug: tag = "DEBUG"; break;
        case LogLevel::Info:  tag = "INFO "; break;
        case LogLevel::Warn:  tag = "WARN "; out = &std::cerr; break;
        case LogLevel::Error: tag = "ERROR"; out = &std::cerr; break;
    }
    *out << "[" << tag << "] " << msg << std::endl;
}

} // namespace engine
