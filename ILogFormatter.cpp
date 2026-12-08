#include "ILogFormatter.h"
#include <stdexcept>

std::string TextFormatter::format(const LogEvent& event) const {
    return "[" + event.timestamp + "] [" + event.level + "] [" + event.source + "] " + event.message;
}

std::string JsonFormatter::format(const LogEvent& event) const {
    std::string safeSource = "";
    for (size_t i = 0; i < event.source.size(); ++i) {
        char c = event.source[i];
        if (c == '"' || c == '\\') safeSource += '\\';
        if (c == '\n') { safeSource += "\\n"; continue; }
        safeSource += c;
    }

    std::string safeMsg = "";
    for (size_t i = 0; i < event.message.size(); ++i) {
        char c = event.message[i];
        if (c == '"' || c == '\\') safeMsg += '\\';
        if (c == '\n') { safeMsg += "\\n"; continue; }
        safeMsg += c;
    }

    return "{\"timestamp\": \"" + event.timestamp + "\", \"level\": \"" + event.level + "\", \"source\": \"" + safeSource + "\", \"message\": \"" + safeMsg + "\"}";
}

std::string CsvFormatter::format(const LogEvent& event) const {
    std::string ts = event.timestamp;
    std::string lvl = event.level;
    std::string src = event.source;
    std::string msg = event.message;

    for (size_t i = 0; i < src.size(); ++i) {
        if (src[i] == ';' || src[i] == '\n' || src[i] == '\r') src[i] = ' ';
    }
    for (size_t i = 0; i < msg.size(); ++i) {
        if (msg[i] == ';' || msg[i] == '\n' || msg[i] == '\r') msg[i] = ' ';
    }

    return ts + ";" + lvl + ";" + src + ";" + msg;
}

std::unique_ptr<ILogFormatter> createFormatter(const std::string& type) {
    if (type == "text") return std::make_unique<TextFormatter>();
    if (type == "json") return std::make_unique<JsonFormatter>();
    if (type == "csv")  return std::make_unique<CsvFormatter>();
    throw std::invalid_argument("неизвестный формат: " + type);
}