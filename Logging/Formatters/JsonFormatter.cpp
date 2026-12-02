#include"JsonFormatter.h"
#include"LogEvent.h"

#include<string>
#include<sstream>

std::string escapingJSON(const std::string& input){
    std::ostringstream oss;
    for(char curr : input){
        switch(curr){
        case '"':
            oss << "\\\"";
            break;
        case '\\':
            oss << "\\\\";
            break;
        case '\n':
            oss << "\\n";
            break;
        case '\r':
            oss << "\\r";
            break;
        case '\t':
            oss << "\\t";
            break;
        default:
            oss << curr;
            break;
        }
    }
    return oss.str();
}

std::string JsonFormatter::format(const LogEvent& event){
    std::ostringstream oss;
    oss << "{"
    << "\"timestamp\": \"" << event.timestamp << "\", "
    << "\"level\": \"" << levelToString(event.level) << "\", "
    << "\"source\": \"" << escapingJSON(event.source) << "\", "
    << "\"message\": \"" << escapingJSON(event.message) << "\""
    << "}";
    return oss.str();
}