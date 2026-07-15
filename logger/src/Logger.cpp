#include "logger/Logger.h"

#include <utility>

#include "logger/FileSink.h"
#include "logger/SocketSink.h"

namespace logger {

Logger::Logger(std::unique_ptr<ILogSink> sink, LogLevel defaultLevel)
    : sink_(std::move(sink)), defaultLevel_(defaultLevel) {}

bool Logger::isReady() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return sink_ != nullptr && sink_->isReady();
}

void Logger::setDefaultLevel(LogLevel level) {
    std::lock_guard<std::mutex> lock(mutex_);
    defaultLevel_ = level;
}

LogLevel Logger::defaultLevel() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return defaultLevel_;
}

bool Logger::log(const std::string& text, LogLevel level) {
    std::lock_guard<std::mutex> lock(mutex_);
    if (sink_ == nullptr || !sink_->isReady()) {
        return false;
    }
    if (level < defaultLevel_) {
        return true;
    }

    LogMessage message;
    message.text = text;
    message.level = level;
    message.timestamp = std::chrono::system_clock::now();
    return sink_->write(message);
}

bool Logger::log(const std::string& text) {
    return log(text, defaultLevel());
}

bool Logger::info(const std::string& text) {
    return log(text, LogLevel::Info);
}

bool Logger::warning(const std::string& text) {
    return log(text, LogLevel::Warning);
}

bool Logger::error(const std::string& text) {
    return log(text, LogLevel::Error);
}

std::unique_ptr<Logger> makeFileLogger(const std::string& filename, LogLevel defaultLevel) {
    auto sink = std::make_unique<FileSink>(filename);
    if (!sink->isReady()) {
        return nullptr;
    }
    return std::make_unique<Logger>(std::move(sink), defaultLevel);
}

std::unique_ptr<Logger> makeSocketLogger(const std::string& host, std::uint16_t port,
                                         LogLevel defaultLevel) {
    auto sink = std::make_unique<SocketSink>(host, port);
    if (!sink->isReady()) {
        return nullptr;
    }
    return std::make_unique<Logger>(std::move(sink), defaultLevel);
}

}
