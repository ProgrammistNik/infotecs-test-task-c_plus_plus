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

    LogMessage parsed;
    CHECK(logger::parseLogLine(line, parsed));
    CHECK(parsed.level == LogLevel::Warning);
    CHECK_EQ(parsed.text, std::string("disk is almost full"));

    LogMessage bracketed;
    bracketed.text = "value [42] processed";
    bracketed.level = LogLevel::Error;
    bracketed.timestamp = std::chrono::system_clock::now();
    const std::string bracketLine = logger::formatLogMessage(bracketed);
    LogMessage bracketParsed;
    CHECK(logger::parseLogLine(bracketLine, bracketParsed));
    CHECK(bracketParsed.level == LogLevel::Error);
    CHECK_EQ(bracketParsed.text, std::string("value [42] processed"));

    LogMessage garbage;
    CHECK(!logger::parseLogLine("not a valid log line", garbage));

    const std::string stamp = logger::formatTimestamp(message.timestamp);
    CHECK_EQ(stamp.size(), static_cast<std::size_t>(23));

    REPORT_RESULTS();
}
