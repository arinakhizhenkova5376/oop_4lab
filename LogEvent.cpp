#define _CRT_SECURE_NO_WARNINGS
#include "LogEvent.h"
#include <ctime>

LogEvent::LogEvent(const std::string& lvl, const std::string& src, const std::string& msg) {
    timestamp = getCurrentTimestamp();
    level = lvl;
    source = src;
    message = msg;
}

std::string LogEvent::getCurrentTimestamp() {
    std::time_t t = std::time(nullptr);
    char buf[30];
    std::strftime(buf, sizeof(buf), "%Y-%m-%dT%H:%M:%S", std::localtime(&t));
    return std::string(buf);
}