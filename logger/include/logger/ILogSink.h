#ifndef LOGGER_ILOG_SINK_H
#define LOGGER_ILOG_SINK_H

#include "logger/LogMessage.h"

namespace logger {

class ILogSink {
public:
    virtual ~ILogSink() = default;

    virtual bool isReady() const = 0;

    virtual bool write(const LogMessage& message) = 0;
};

}

#endif
