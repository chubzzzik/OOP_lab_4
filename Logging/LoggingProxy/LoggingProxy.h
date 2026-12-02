#pragma once

#include"ILogger.h"

#include<memory>

class LogEvent;

class LoggingProxy:public ILogger{
    private:
    std::unique_ptr<ILogger> currentLogger_;

    public:
    LoggingProxy(std::unique_ptr<ILogger>);
    void log(const LogEvent&) override;
    void setLogger(std::unique_ptr<ILogger>);
    void setFormatter(std::unique_ptr<ILogFormatter>) override;
};