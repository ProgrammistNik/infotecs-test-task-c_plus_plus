#include "logger/SocketSink.h"

#include <netdb.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>

#include <cerrno>
#include <cstring>
#include <string>

#ifndef MSG_NOSIGNAL
#define MSG_NOSIGNAL 0
#endif

namespace logger {

namespace {

int connectTo(const std::string& host, std::uint16_t port) {
    addrinfo hints{};
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;

    const std::string portText = std::to_string(port);

    addrinfo* result = nullptr;
    if (getaddrinfo(host.c_str(), portText.c_str(), &hints, &result) != 0) {
        return -1;
    }

    int fd = -1;
    for (addrinfo* candidate = result; candidate != nullptr; candidate = candidate->ai_next) {
        fd = ::socket(candidate->ai_family, candidate->ai_socktype, candidate->ai_protocol);
        if (fd < 0) {
            continue;
        }
#ifdef SO_NOSIGPIPE
        int noSigPipe = 1;
        ::setsockopt(fd, SOL_SOCKET, SO_NOSIGPIPE, &noSigPipe, sizeof(noSigPipe));
#endif
        if (::connect(fd, candidate->ai_addr, candidate->ai_addrlen) == 0) {
            break;
        }
        ::close(fd);
        fd = -1;
    }

    freeaddrinfo(result);
    return fd;
}

}

SocketSink::SocketSink(const std::string& host, std::uint16_t port)
    : host_(host), port_(port) {
    fd_ = connectTo(host_, port_);
}

SocketSink::~SocketSink() {
    if (fd_ >= 0) {
        ::close(fd_);
    }
}

bool SocketSink::isReady() const {
    return fd_ >= 0;
}

bool SocketSink::sendAll(const char* data, std::size_t size) {
    std::size_t sent = 0;
    while (sent < size) {
        const ssize_t written = ::send(fd_, data + sent, size - sent, MSG_NOSIGNAL);
        if (written < 0) {
            if (errno == EINTR) {
                continue;
            }
            return false;
        }
        sent += static_cast<std::size_t>(written);
    }
    return true;
}

bool SocketSink::write(const LogMessage& message) {
    if (fd_ < 0) {
        fd_ = connectTo(host_, port_);
        if (fd_ < 0) {
            return false;
        }
    }

    std::string line = formatLogMessage(message);
    line.push_back('\n');

    if (!sendAll(line.data(), line.size())) {
        ::close(fd_);
        fd_ = -1;
        return false;
    }
    return true;
}

}
