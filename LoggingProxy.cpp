#include "LoggingProxy.h"
#include <iostream>
#include <stdexcept>

LoggingProxy* LoggingProxy::instance_ = nullptr;

LoggingProxy::LoggingProxy() {
    currentLogger_ = std::make_unique<ConsoleLogger>();
    currentLogger_->setFormatter(nullptr); 
    formatter_ = std::make_unique<TextFormatter>();
    instance_ = this;
}

LoggingProxy::~LoggingProxy() {
    if (instance_ == this) {
        instance_ = nullptr;
    }
}

void LoggingProxy::log(const LogEvent& event) {
    if (!currentLogger_ || !formatter_) return;

    std::string formattedText = formatter_->format(event);

    LogEvent readyEvent(event.level, event.source, formattedText);
    readyEvent.timestamp = event.timestamp;
    currentLogger_->log(readyEvent);
}

void LoggingProxy::log(const std::string& level, const std::string& source, const std::string& message) {
    LogEvent ev(level, source, message);
    log(ev);
}

void LoggingProxy::setLogger(std::unique_ptr<ILogger> newLogger) {
    if (!newLogger) return;
    newLogger->setFormatter(nullptr);
    currentLogger_ = std::move(newLogger);
}

void LoggingProxy::setFormatter(std::unique_ptr<ILogFormatter> newFormatter) {
    if (!newFormatter) return;
    formatter_ = std::move(newFormatter);
}

void LoggingProxy::setLoggerFromString(const std::string& type, const std::string& filename) {
    if (type == "console") {
        setLogger(std::make_unique<ConsoleLogger>());
    } else if (type == "file") {
        if (filename.empty()) {
            throw std::invalid_argument("укажите имя файла для логов");
        }
        auto fileLog = std::make_unique<FileLogger>(filename);
        setLogger(std::move(fileLog));
    } else if (type == "null") {
        setLogger(std::make_unique<NullLogger>());
    } else {
        throw std::invalid_argument("неизвестный логгер: " + type);
    }
}

void LoggingProxy::setFormatterFromString(const std::string& type) {
    setFormatter(createFormatter(type));
}

void LoggingProxy::log(const std::string& source, const std::string& message) {
    if (instance_ != nullptr) {
        instance_->log("INFO", source, message);
    } else {
        std::cout << "[" << source << "] " << message << "\n";
    }
}
