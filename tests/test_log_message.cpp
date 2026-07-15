#include <chrono>
#include <string>

#include "logger/LogMessage.h"
#include "test_framework.h"

using logger::LogLevel;
using logger::LogMessage;

int main() {
    LogMessage message;
    message.text = "disk is almost full";
    message.level = LogLevel::Warning;
    message.timestamp = std::chrono::system_clock::now();

    const std::string line = logger::formatLogMessage(message);
    CHECK(line.find("[WARNING]") != std::string::npos);
    CHECK(line.find("disk is almost full") != std::string::npos);

    LogMessage errorMessage;
    errorMessage.text = "boom";
    errorMessage.level = LogLevel::Error;
    errorMessage.timestamp = std::chrono::system_clock::now();
    const std::string errorLine = logger::formatLogMessage(errorMessage);
    CHECK(errorLine.find("[ERROR] boom") != std::string::npos);

    const std::string stamp = logger::formatTimestamp(message.timestamp);
    CHECK_EQ(stamp.size(), static_cast<std::size_t>(23));

    REPORT_RESULTS();
}
