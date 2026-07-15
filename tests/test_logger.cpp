#include <cstdio>
#include <fstream>
#include <string>
#include <vector>

#include "logger/Logger.h"
#include "test_framework.h"

using logger::LogLevel;

namespace {

std::vector<std::string> readLines(const std::string& path) {
    std::vector<std::string> lines;
    std::ifstream stream(path);
    std::string line;
    while (std::getline(stream, line)) {
        lines.push_back(line);
    }
    return lines;
}

}

int main() {
    const std::string path = "test_logger_output.log";
    std::remove(path.c_str());

    {
        auto log = logger::makeFileLogger(path, LogLevel::Warning);
        CHECK(log != nullptr);
        if (log == nullptr) {
            REPORT_RESULTS();
        }

        CHECK(log->log("dropped below threshold", LogLevel::Info));
        CHECK(log->log("a warning", LogLevel::Warning));
        CHECK(log->log("an error", LogLevel::Error));

        log->setDefaultLevel(LogLevel::Info);
        CHECK(log->defaultLevel() == LogLevel::Info);
        CHECK(log->log("now visible", LogLevel::Info));

        CHECK(log->log("uses default level"));
    }

    const std::vector<std::string> lines = readLines(path);
    CHECK_EQ(lines.size(), static_cast<std::size_t>(4));

    CHECK(lines[0].find("a warning") != std::string::npos);
    CHECK(lines[0].find("[WARNING]") != std::string::npos);
    CHECK(lines[1].find("an error") != std::string::npos);
    CHECK(lines[2].find("now visible") != std::string::npos);
    CHECK(lines[3].find("[INFO]") != std::string::npos);

    for (const std::string& line : lines) {
        CHECK(line.find("dropped below threshold") == std::string::npos);
    }

    std::remove(path.c_str());
    REPORT_RESULTS();
}
