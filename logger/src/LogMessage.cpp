#include "logger/LogMessage.h"

#include <array>
#include <cstdio>
#include <ctime>
#include <iomanip>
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

bool parseLogLine(const std::string& line, LogMessage& out) {
    const std::size_t levelOpen = line.find(" [");
    if (levelOpen == std::string::npos) {
        return false;
    }
    const std::size_t levelClose = line.find("] ", levelOpen);
    if (levelClose == std::string::npos) {
        return false;
    }

    const std::string timestampText = line.substr(0, levelOpen);
    const std::string levelText = line.substr(levelOpen + 2, levelClose - (levelOpen + 2));
    const std::string text = line.substr(levelClose + 2);

    LogLevel level;
    if (!parseLogLevel(levelText, level)) {
        return false;
    }

    out.level = level;
    out.text = text;
    out.timestamp = std::chrono::system_clock::now();

    std::tm parsed{};
    std::istringstream timestampStream(timestampText);
    timestampStream >> std::get_time(&parsed, "%Y-%m-%d %H:%M:%S");
    if (!timestampStream.fail()) {
        const std::time_t asTime = std::mktime(&parsed);
        if (asTime != -1) {
            out.timestamp = std::chrono::system_clock::from_time_t(asTime);
        }
    }

    return true;
}

}
