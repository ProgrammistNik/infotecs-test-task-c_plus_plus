#include <chrono>

#include "Statistics.h"
#include "logger/LogMessage.h"
#include "test_framework.h"

using logger::LogLevel;
using logger::LogMessage;
using stats::Statistics;

namespace {

LogMessage make(const std::string& text, LogLevel level) {
    LogMessage message;
    message.text = text;
    message.level = level;
    message.timestamp = std::chrono::system_clock::now();
    return message;
}

}

int main() {
    Statistics statistics;
    const auto now = Statistics::Clock::now();

    CHECK_EQ(statistics.total(), static_cast<std::size_t>(0));
    CHECK_EQ(statistics.minLength(), static_cast<std::size_t>(0));
    CHECK(!statistics.dirty());

    statistics.add(make("ab", LogLevel::Info), now);
    statistics.add(make("abcd", LogLevel::Warning), now);
    statistics.add(make("abcdef", LogLevel::Warning), now);

    CHECK(statistics.dirty());
    CHECK_EQ(statistics.total(), static_cast<std::size_t>(3));
    CHECK_EQ(statistics.countByLevel(LogLevel::Info), static_cast<std::size_t>(1));
    CHECK_EQ(statistics.countByLevel(LogLevel::Warning), static_cast<std::size_t>(2));
    CHECK_EQ(statistics.countByLevel(LogLevel::Error), static_cast<std::size_t>(0));

    CHECK_EQ(statistics.minLength(), static_cast<std::size_t>(2));
    CHECK_EQ(statistics.maxLength(), static_cast<std::size_t>(6));
    CHECK(statistics.averageLength() > 3.99 && statistics.averageLength() < 4.01);

    CHECK_EQ(statistics.countLastHour(now), static_cast<std::size_t>(3));

    const auto future = now + std::chrono::hours(2);
    CHECK_EQ(statistics.countLastHour(future), static_cast<std::size_t>(0));

    statistics.clearDirty();
    CHECK(!statistics.dirty());

    REPORT_RESULTS();
}
