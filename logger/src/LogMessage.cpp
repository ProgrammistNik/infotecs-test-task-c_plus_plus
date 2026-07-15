#include "logger/LogMessage.h"

#include <array>
#include <cstdio>
#include <ctime>
#include <sstream>

namespace logger {

std::string formatTimestamp(std::chrono::system_clock::time_point timestamp) {
    const auto time = std::chrono::system_clock::to_time_t(timestamp);
    const auto sinceEpoch = timestamp.time_since_epoch();
    const auto millis =
        std::chrono::duration_cast<std::chrono::milliseconds>(sinceEpoch).count() % 1000;

    std::tm localTime{};
#if defined(_WIN32)
    localtime_s(&localTime, &time);
#else
    localtime_r(&time, &localTime);
#endif

    std::array<char, 32> buffer{};
    std::strftime(buffer.data(), buffer.size(), "%Y-%m-%d %H:%M:%S", &localTime);

    std::array<char, 48> result{};
    std::snprintf(result.data(), result.size(), "%s.%03lld", buffer.data(),
                  static_cast<long long>(millis));
    return std::string(result.data());
}

std::string formatLogMessage(const LogMessage& message) {
    std::ostringstream stream;
    stream << formatTimestamp(message.timestamp) << " [" << toString(message.level) << "] "
           << message.text;
    return stream.str();
}

}
