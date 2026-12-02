#include"TextFormatter.h"
#include"LogEvent.h"

#include<string>
#include<sstream>

std::string TextFormatter::format(const LogEvent& event){
    std::ostringstream oss;
    oss << "[" << event.timestamp << "] "
        << "[" << levelToString(event.level) << "] "
        << "[" << event.source << "] "
        << event.message;
    return oss.str();
}