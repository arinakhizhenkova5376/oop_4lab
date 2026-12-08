#pragma once
#include <string>
#include <fstream>
#include <memory>
#include "LogEvent.h"
#include "ILogFormatter.h"

class ILogger {
public:
    virtual ~ILogger() = default;
    virtual void log(const LogEvent& event) = 0;
    virtual void setFormatter(std::unique_ptr<ILogFormatter> formatter) = 0;
};

class ConsoleLogger : public ILogger {
private:
    std::unique_ptr<ILogFormatter> formatter_;
public:
    ConsoleLogger();
    void log(const LogEvent& event) override;
    void setFormatter(std::unique_ptr<ILogFormatter> formatter) override;
};

class FileLogger : public ILogger {
private:
    std::ofstream file_;
    std::unique_ptr<ILogFormatter> formatter_;
public:
    explicit FileLogger(const std::string& filename);
    ~FileLogger() override;

    FileLogger(const FileLogger&) = delete;
    FileLogger& operator=(const FileLogger&) = delete;

    void log(const LogEvent& event) override;
    void setFormatter(std::unique_ptr<ILogFormatter> formatter) override;
};

class NullLogger : public ILogger {
public:
    void log(const LogEvent&) override {}
    void setFormatter(std::unique_ptr<ILogFormatter>) override {}
};