#ifndef LOGGER_LOG_LEVEL_H
#define LOGGER_LOG_LEVEL_H

#include <string>

namespace logger {

enum class LogLevel {
    Info = 0,
    Warning = 1,
    Error = 2
};

std::string toString(LogLevel level);

bool parseLogLevel(const std::string& text, LogLevel& out);

}

#endif
