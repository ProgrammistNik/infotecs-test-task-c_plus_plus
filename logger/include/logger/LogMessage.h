#ifndef LOGGER_LOG_MESSAGE_H
#define LOGGER_LOG_MESSAGE_H

#include <chrono>
#include <string>

#include "logger/LogLevel.h"

namespace logger {

struct LogMessage {
    std::string text;
    LogLevel level = LogLevel::Info;
    std::chrono::system_clock::time_point timestamp;
};

std::string formatTimestamp(std::chrono::system_clock::time_point timestamp);

std::string formatLogMessage(const LogMessage& message);

bool parseLogLine(const std::string& line, LogMessage& out);

}

#endif
