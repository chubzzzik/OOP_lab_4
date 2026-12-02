#include"CsvFormatter.h"
#include"LogEvent.h"

#include<string>
#include<sstream>

std::string escapingCSV(const std::string& input){
    std::ostringstream oss;
    for(char curr : input){
        switch(curr){
        case ';':
            oss << " ";
            break;
        case '\n':
            oss << " ";
            break;
        case '\r':
            oss << " ";
            break;
        default:
            oss << curr;
            break;
        }
    }
    return oss.str();
}

std::string CsvFormatter::format(const LogEvent& event){
    std::ostringstream oss;
    oss << event.timestamp << ";"
        << levelToString(event.level) << ";"
        << escapingCSV(event.source) << ";"
        << escapingCSV(event.message);
    return oss.str();
}