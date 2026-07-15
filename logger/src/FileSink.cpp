#include "logger/FileSink.h"

namespace logger {

FileSink::FileSink(const std::string& filename)
    : stream_(filename, std::ios::out | std::ios::app) {}

FileSink::~FileSink() {
    if (stream_.is_open()) {
        stream_.flush();
    }
}

bool FileSink::isReady() const {
    return stream_.is_open() && stream_.good();
}

bool FileSink::write(const LogMessage& message) {
    if (!isReady()) {
        return false;
    }
    stream_ << formatLogMessage(message) << '\n';
    stream_.flush();
    return stream_.good();
}

}
