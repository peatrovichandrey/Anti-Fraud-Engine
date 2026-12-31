#pragma once

#include <ostream>
#include <string_view>

enum class LogLevel {
    Debug,
    Info,
    Warning,
    Error
};

class Logger {
private:
    std::ostream& output_;
    LogLevel minLevel_;

    static const char* levelToString(LogLevel level);

public:
    Logger(
        std::ostream& output,
        LogLevel minLevel = LogLevel::Info
    );

    void log(LogLevel level, std::string_view message);
};
