#include "Statistics.h"

#include <sstream>

namespace stats {

namespace {

std::size_t levelIndex(logger::LogLevel level) {
    return static_cast<std::size_t>(level);
}

}

void Statistics::add(const logger::LogMessage& message, Clock::time_point arrival) {
    const std::size_t length = message.text.size();

    if (total_ == 0) {
        minLength_ = length;
        maxLength_ = length;
    } else {
        if (length < minLength_) {
            minLength_ = length;
        }
        if (length > maxLength_) {
            maxLength_ = length;
        }
    }

    ++total_;
    ++perLevel_[levelIndex(message.level)];
    sumLength_ += length;
    arrivals_.push_back(arrival);
    dirty_ = true;
}

std::size_t Statistics::total() const {
    return total_;
}

std::size_t Statistics::countByLevel(logger::LogLevel level) const {
    return perLevel_[levelIndex(level)];
}

std::size_t Statistics::countLastHour(Clock::time_point now) {
    const Clock::time_point threshold = now - std::chrono::hours(1);
    while (!arrivals_.empty() && arrivals_.front() < threshold) {
        arrivals_.pop_front();
    }
    return arrivals_.size();
}

std::size_t Statistics::minLength() const {
    return total_ == 0 ? 0 : minLength_;
}

std::size_t Statistics::maxLength() const {
    return total_ == 0 ? 0 : maxLength_;
}

double Statistics::averageLength() const {
    if (total_ == 0) {
        return 0.0;
    }
    return static_cast<double>(sumLength_) / static_cast<double>(total_);
}

bool Statistics::dirty() const {
    return dirty_;
}

void Statistics::clearDirty() {
    dirty_ = false;
}

std::string Statistics::render(Clock::time_point now) {
    std::ostringstream out;
    out << "===== statistics =====\n";
    out << "total messages: " << total_ << '\n';
    out << "  INFO:    " << countByLevel(logger::LogLevel::Info) << '\n';
    out << "  WARNING: " << countByLevel(logger::LogLevel::Warning) << '\n';
    out << "  ERROR:   " << countByLevel(logger::LogLevel::Error) << '\n';
    out << "last hour: " << countLastHour(now) << '\n';
    out << "length min/max/avg: " << minLength() << " / " << maxLength() << " / ";
    out.setf(std::ios::fixed);
    out.precision(2);
    out << averageLength() << '\n';
    out << "======================";
    return out.str();
}

}
