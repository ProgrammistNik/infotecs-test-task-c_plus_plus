#ifndef LOGGER_FILE_SINK_H
#define LOGGER_FILE_SINK_H

#include <fstream>
#include <string>

#include "logger/ILogSink.h"

namespace logger {

class FileSink : public ILogSink {
public:
    explicit FileSink(const std::string& filename);
    ~FileSink() override;

    FileSink(const FileSink&) = delete;
    FileSink& operator=(const FileSink&) = delete;

    bool isReady() const override;
    bool write(const LogMessage& message) override;

private:
    std::ofstream stream_;
};

}

#endif
