#include <iostream>
#include <memory>
#include <string>
#include <thread>
#include <utility>

#include "ThreadSafeQueue.h"
#include "logger/Logger.h"

namespace {

enum class RequestType {
    Message,
    SetDefaultLevel
};

struct LogRequest {
    RequestType type = RequestType::Message;
    std::string text;
    logger::LogLevel level = logger::LogLevel::Info;
    bool hasLevel = false;
};

struct Options {
    std::string filename;
    logger::LogLevel defaultLevel = logger::LogLevel::Info;
    bool valid = false;
};

void printUsage(const char* program) {
    std::cerr << "Usage: " << program << " <logfile> <level>\n"
              << "Levels: info | warning | error\n";
}

Options parseOptions(int argc, char** argv) {
    Options options;
    if (argc != 3) {
        return options;
    }
    options.filename = argv[1];
    if (!logger::parseLogLevel(argv[2], options.defaultLevel)) {
        return options;
    }
    options.valid = true;
    return options;
}

bool parseInputLine(const std::string& line, LogRequest& request) {
    const std::size_t start = line.find_first_not_of(" \t");
    if (start == std::string::npos) {
        return false;
    }

    const std::size_t firstEnd = line.find_first_of(" \t", start);
    const std::string firstToken = line.substr(start, firstEnd - start);

    logger::LogLevel level;
    if (logger::parseLogLevel(firstToken, level)) {
        request.level = level;
        request.hasLevel = true;
        if (firstEnd == std::string::npos) {
            request.text.clear();
        } else {
            const std::size_t textStart = line.find_first_not_of(" \t", firstEnd);
            request.text = (textStart == std::string::npos) ? std::string() : line.substr(textStart);
        }
    } else {
        request.hasLevel = false;
        request.text = line.substr(start);
    }
    return true;
}

}

int main(int argc, char** argv) {
    const Options options = parseOptions(argc, argv);
    if (!options.valid) {
        printUsage(argv[0]);
        return 1;
    }

    auto log = logger::makeFileLogger(options.filename, options.defaultLevel);
    if (!log) {
        std::cerr << "Error: unable to open log file '" << options.filename << "'\n";
        return 1;
    }

    app::ThreadSafeQueue<LogRequest> queue;

    std::thread writer([&queue, &log]() {
        LogRequest request;
        while (queue.waitAndPop(request)) {
            if (request.type == RequestType::SetDefaultLevel) {
                log->setDefaultLevel(request.level);
                continue;
            }
            const bool ok = request.hasLevel ? log->log(request.text, request.level)
                                             : log->log(request.text);
            if (!ok) {
                std::cerr << "Error: failed to write log message\n";
            }
        }
    });

    std::cout << "Enter messages. Format: [level] text\n"
              << "Commands: /level <info|warning|error>, /quit\n";

    std::string line;
    while (std::getline(std::cin, line)) {
        if (line == "/quit" || line == "/exit") {
            break;
        }

        if (line.rfind("/level ", 0) == 0) {
            logger::LogLevel level;
            if (logger::parseLogLevel(line.substr(7), level)) {
                LogRequest request;
                request.type = RequestType::SetDefaultLevel;
                request.level = level;
                queue.push(std::move(request));
                std::cout << "Default level set to " << logger::toString(level) << '\n';
            } else {
                std::cout << "Unknown level\n";
            }
            continue;
        }

        LogRequest request;
        if (parseInputLine(line, request)) {
            queue.push(std::move(request));
        }
    }

    queue.stop();
    writer.join();
    return 0;
}
