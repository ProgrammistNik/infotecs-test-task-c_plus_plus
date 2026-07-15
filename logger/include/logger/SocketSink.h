#ifndef LOGGER_SOCKET_SINK_H
#define LOGGER_SOCKET_SINK_H

#include <cstdint>
#include <string>

#include "logger/ILogSink.h"

namespace logger {

class SocketSink : public ILogSink {
public:
    SocketSink(const std::string& host, std::uint16_t port);
    ~SocketSink() override;

    SocketSink(const SocketSink&) = delete;
    SocketSink& operator=(const SocketSink&) = delete;

    bool isReady() const override;
    bool write(const LogMessage& message) override;

private:
    bool sendAll(const char* data, std::size_t size);

    std::string host_;
    std::uint16_t port_;
    int fd_ = -1;
};

}

#endif
