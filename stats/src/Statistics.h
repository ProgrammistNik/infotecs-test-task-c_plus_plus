#ifndef STATS_STATISTICS_H
#define STATS_STATISTICS_H

#include <chrono>
#include <cstddef>
#include <deque>
#include <string>

#include "logger/LogMessage.h"

namespace stats {

class Statistics {
public:
    using Clock = std::chrono::system_clock;

    void add(const logger::LogMessage& message, Clock::time_point arrival);

    std::size_t total() const;
    std::size_t countByLevel(logger::LogLevel level) const;
    std::size_t countLastHour(Clock::time_point now);

    std::size_t minLength() const;
    std::size_t maxLength() const;
    double averageLength() const;

    bool dirty() const;
    void clearDirty();

    std::string render(Clock::time_point now);

private:
    std::size_t total_ = 0;
    std::size_t perLevel_[3] = {0, 0, 0};
    std::deque<Clock::time_point> arrivals_;

    std::size_t minLength_ = 0;
    std::size_t maxLength_ = 0;
    unsigned long long sumLength_ = 0;

    bool dirty_ = false;
};

}

#endif
