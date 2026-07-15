#include "logger/LogLevel.h"
#include "test_framework.h"

using logger::LogLevel;

int main() {
    CHECK(logger::toString(LogLevel::Info) == "INFO");
    CHECK(logger::toString(LogLevel::Warning) == "WARNING");
    CHECK(logger::toString(LogLevel::Error) == "ERROR");

    LogLevel level;
    CHECK(logger::parseLogLevel("info", level) && level == LogLevel::Info);
    CHECK(logger::parseLogLevel("WARNING", level) && level == LogLevel::Warning);
    CHECK(logger::parseLogLevel("Error", level) && level == LogLevel::Error);
    CHECK(logger::parseLogLevel("warn", level) && level == LogLevel::Warning);
    CHECK(logger::parseLogLevel("2", level) && level == LogLevel::Error);

    CHECK(!logger::parseLogLevel("critical", level));
    CHECK(!logger::parseLogLevel("", level));

    CHECK(LogLevel::Info < LogLevel::Warning);
    CHECK(LogLevel::Warning < LogLevel::Error);

    REPORT_RESULTS();
}
