#include"LogEvent.h"

#include<string>
#include<ctime>
#include<iomanip>
#include<stdexcept>
#include<sstream>

LogEvent::LogEvent(LogLevel lvl, const std::string& src, const std::string& msg):
    timestamp(getCurrentTimestamp()), level(lvl), source(src), message(msg){}

std::string LogEvent::getCurrentTimestamp(){
    auto now = std::time(nullptr);
    auto localTime = std::localtime(&now);
    if(localTime == nullptr){
        throw std::runtime_error("Failed to convert time");
    }
    std::ostringstream oss;
    oss << std::put_time(localTime, "%Y-%m-%dT%H:%M:%S");
    return oss.str();
}