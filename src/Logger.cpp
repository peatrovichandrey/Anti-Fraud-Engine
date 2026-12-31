#include "Logger.hpp"

Logger::Logger(std::ostream& output, LogLevel minLevel)
    : output_(output),
      minLevel_(minLevel)
{
}

const char* Logger::levelToString(LogLevel level) {
    switch (level) {
        case LogLevel::Debug:
            return "DEBUG";
        case LogLevel::Info:
            return "INFO";
        case LogLevel::Warning:
            return "WARNING";
        case LogLevel::Error:
            return "ERROR";
    }

    return "UNKNOWN";
}

void Logger::log(LogLevel level, std::string_view message) {
    if (level < minLevel_) {
        return;
    }

    output_ << "["
            << levelToString(level)
            << "] "
            << message
            << '\n';
}
