#include "logger/LogLevel.h"

#include <algorithm>
#include <cctype>

namespace logger {

std::string toString(LogLevel level) {
    switch (level) {
        case LogLevel::Info:
            return "INFO";
        case LogLevel::Warning:
            return "WARNING";
        case LogLevel::Error:
            return "ERROR";
    }
    return "UNKNOWN";
}

bool parseLogLevel(const std::string& text, LogLevel& out) {
    std::string normalized;
    normalized.reserve(text.size());
    for (char ch : text) {
        normalized.push_back(static_cast<char>(std::toupper(static_cast<unsigned char>(ch))));
    }

    if (normalized == "INFO" || normalized == "0") {
        out = LogLevel::Info;
        return true;
    }
    if (normalized == "WARNING" || normalized == "WARN" || normalized == "1") {
        out = LogLevel::Warning;
        return true;
    }
    if (normalized == "ERROR" || normalized == "ERR" || normalized == "2") {
        out = LogLevel::Error;
        return true;
    }
    return false;
}

}
