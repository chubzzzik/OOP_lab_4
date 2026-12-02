#pragma once

#include<string>

enum class LogLevel{INFO, WARNING, ERROR, ALERT};

struct LogEvent{
    std::string timestamp;
    LogLevel level;
    std::string source;
    std::string message;
};