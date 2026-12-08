#pragma once
#include <string>

struct LogEvent {
    std::string timestamp;
    std::string level;
    std::string source;
    std::string message;

    LogEvent(const std::string& lvl, const std::string& src, const std::string& msg);
    static std::string getCurrentTimestamp();
};