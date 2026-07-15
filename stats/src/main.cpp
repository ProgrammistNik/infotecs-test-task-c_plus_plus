#include <netdb.h>
#include <poll.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>

#include <cerrno>
#include <cstdint>
#include <cstring>
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

#include "Statistics.h"
#include "logger/LogMessage.h"

namespace {

bool parseUnsigned(const std::string& text, unsigned long& out) {
    if (text.empty()) {
        return false;
    }
    unsigned long value = 0;
    for (char ch : text) {
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + static_cast<unsigned long>(ch - '0');
    }
    out = value;
    return true;
}

int createListenSocket(const std::string& host, const std::string& port) {
    addrinfo hints{};
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_flags = AI_PASSIVE;

    const char* node = (host.empty() || host == "*") ? nullptr : host.c_str();

    addrinfo* result = nullptr;
    if (getaddrinfo(node, port.c_str(), &hints, &result) != 0) {
        return -1;
    }

    int fd = -1;
    for (addrinfo* candidate = result; candidate != nullptr; candidate = candidate->ai_next) {
        fd = ::socket(candidate->ai_family, candidate->ai_socktype, candidate->ai_protocol);
        if (fd < 0) {
            continue;
        }
        int reuse = 1;
        ::setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, &reuse, sizeof(reuse));
        if (::bind(fd, candidate->ai_addr, candidate->ai_addrlen) == 0) {
            break;
        }
        ::close(fd);
        fd = -1;
    }

    freeaddrinfo(result);

    if (fd < 0) {
        return -1;
    }
    if (::listen(fd, 16) != 0) {
        ::close(fd);
        return -1;
    }
    return fd;
}

void processLine(const std::string& line, stats::Statistics& statistics) {
    std::cout << line << '\n';

    logger::LogMessage message;
    if (!logger::parseLogLine(line, message)) {
        message.text = line;
        message.level = logger::LogLevel::Info;
    }
    statistics.add(message, stats::Statistics::Clock::now());
}

}

int main(int argc, char** argv) {
    if (argc != 5) {
        std::cerr << "Usage: " << argv[0] << " <host> <port> <N> <T>\n"
                  << "  host: interface to listen on (use * for any)\n"
                  << "  N:    print statistics after every N messages\n"
                  << "  T:    print statistics after T seconds if changed (0 disables)\n";
        return 1;
    }

    const std::string host = argv[1];
    const std::string port = argv[2];

    unsigned long messagesPerReport = 0;
    unsigned long timeoutSeconds = 0;
    if (!parseUnsigned(argv[3], messagesPerReport) || messagesPerReport == 0) {
        std::cerr << "Error: N must be a positive integer\n";
        return 1;
    }
    if (!parseUnsigned(argv[4], timeoutSeconds)) {
        std::cerr << "Error: T must be a non-negative integer\n";
        return 1;
    }

    const int listenFd = createListenSocket(host, port);
    if (listenFd < 0) {
        std::cerr << "Error: unable to listen on " << host << ":" << port << '\n';
        return 1;
    }

    std::cout << "Listening on " << host << ":" << port << std::endl;

    stats::Statistics statistics;
    std::vector<pollfd> fds;
    fds.push_back(pollfd{listenFd, POLLIN, 0});
    std::unordered_map<int, std::string> buffers;

    const int timeoutMs = (timeoutSeconds == 0) ? -1 : static_cast<int>(timeoutSeconds * 1000);
    char readBuffer[4096];

    while (true) {
        const int ready = ::poll(fds.data(), fds.size(), timeoutMs);
        if (ready < 0) {
            if (errno == EINTR) {
                continue;
            }
            std::cerr << "Error: poll failed\n";
            break;
        }
        if (ready == 0) {
            if (statistics.dirty()) {
                std::cout << statistics.render(stats::Statistics::Clock::now()) << std::endl;
                statistics.clearDirty();
            }
            continue;
        }

        std::vector<int> toRemove;
        const std::size_t count = fds.size();
        for (std::size_t i = 0; i < count; ++i) {
            if (fds[i].revents == 0) {
                continue;
            }

            if (fds[i].fd == listenFd) {
                const int clientFd = ::accept(listenFd, nullptr, nullptr);
                if (clientFd >= 0) {
                    fds.push_back(pollfd{clientFd, POLLIN, 0});
                    buffers[clientFd] = std::string();
                }
                continue;
            }

            const int clientFd = fds[i].fd;
            const ssize_t bytes = ::recv(clientFd, readBuffer, sizeof(readBuffer), 0);
            if (bytes <= 0) {
                if (bytes < 0 && errno == EINTR) {
                    continue;
                }
                toRemove.push_back(clientFd);
                continue;
            }

            std::string& buffer = buffers[clientFd];
            buffer.append(readBuffer, static_cast<std::size_t>(bytes));

            std::size_t newline;
            while ((newline = buffer.find('\n')) != std::string::npos) {
                std::string line = buffer.substr(0, newline);
                buffer.erase(0, newline + 1);
                if (!line.empty() && line.back() == '\r') {
                    line.pop_back();
                }
                if (line.empty()) {
                    continue;
                }

                processLine(line, statistics);

                if (statistics.total() % messagesPerReport == 0) {
                    std::cout << statistics.render(stats::Statistics::Clock::now()) << std::endl;
                    statistics.clearDirty();
                }
            }
        }

        for (int fd : toRemove) {
            ::close(fd);
            buffers.erase(fd);
            for (std::size_t i = 0; i < fds.size(); ++i) {
                if (fds[i].fd == fd) {
                    fds.erase(fds.begin() + static_cast<std::ptrdiff_t>(i));
                    break;
                }
            }
        }
    }

    ::close(listenFd);
    return 0;
}
