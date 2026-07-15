#ifndef LOGGER_LOGGER_H
#define LOGGER_LOGGER_H

#include <cstdint>
#include <memory>
#include <mutex>
#include <string>

#include "logger/ILogSink.h"
#include "logger/LogLevel.h"

namespace logger {

class Logger {
public:
    Logger(std::unique_ptr<ILogSink> sink, LogLevel defaultLevel);

    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;

    bool isReady() const;

    void setDefaultLevel(LogLevel level);
    LogLevel defaultLevel() const;

    bool log(const std::string& text, LogLevel level);
    bool log(const std::string& text);

    bool info(const std::string& text);
    bool warning(const std::string& text);
    bool error(const std::string& text);

private:
    std::unique_ptr<ILogSink> sink_;
    LogLevel defaultLevel_;
    mutable std::mutex mutex_;
};

std::unique_ptr<Logger> makeFileLogger(const std::string& filename, LogLevel defaultLevel);

std::unique_ptr<Logger> makeSocketLogger(const std::string& host, std::uint16_t port, LogLevel defaultLevel);

}

#endif
