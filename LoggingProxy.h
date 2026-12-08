#pragma once
#include <memory>
#include <string>
#include "ILogger.h"
#include "ILogFormatter.h"

class LoggingProxy : public ILogger {
private:
    std::unique_ptr<ILogger> currentLogger_;
    std::unique_ptr<ILogFormatter> formatter_;
    static LoggingProxy* instance_;

public:
    LoggingProxy();
    ~LoggingProxy() override;

    void log(const LogEvent& event) override;
    void log(const std::string& level, const std::string& source, const std::string& message);

    void setLogger(std::unique_ptr<ILogger> newLogger);
    void setFormatter(std::unique_ptr<ILogFormatter> newFormatter) override;

    void setLoggerFromString(const std::string& type, const std::string& filename = "");
    void setFormatterFromString(const std::string& type);

    static void log(const std::string& source, const std::string& message);
};