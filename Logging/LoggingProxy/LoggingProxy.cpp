#include"LoggingProxy.h"

#include<memory>
#include<stdexcept>

LoggingProxy::LoggingProxy(std::unique_ptr<ILogger> logger){
    if(logger == nullptr){
        throw std::invalid_argument("This logger is not exist");
    }
    currentLogger_ = std::move(logger);
}