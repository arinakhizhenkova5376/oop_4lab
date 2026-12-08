#include "ILogger.h"
#include <iostream>
#include <stdexcept>

ConsoleLogger::ConsoleLogger() {
    formatter_ = std::make_unique<TextFormatter>();
}

void ConsoleLogger::log(const LogEvent& event) {
    if (formatter_) {
        std::cout << formatter_->format(event) << "\n";
    } else {
        std::cout << event.message << "\n";
    }
}

void ConsoleLogger::setFormatter(std::unique_ptr<ILogFormatter> formatter) {
    formatter_ = std::move(formatter);
}

FileLogger::FileLogger(const std::string& filename) {
    formatter_ = std::make_unique<TextFormatter>();
    file_.open(filename, std::ios::app);
    if (!file_.is_open()) {
        throw std::runtime_error("не удалось открыть файл: " + filename);
    }
}

FileLogger::~FileLogger() {
    if (file_.is_open()) {
        file_.close();
    }
}

void FileLogger::log(const LogEvent& event) {
    if (!file_.is_open()) {
        throw std::runtime_error("файл логов не открыт");
    }
    if (formatter_) {
        file_ << formatter_->format(event) << "\n";
    } else {
        file_ << event.message << "\n";
    }
}

void FileLogger::setFormatter(std::unique_ptr<ILogFormatter> formatter) {
    formatter_ = std::move(formatter);
}