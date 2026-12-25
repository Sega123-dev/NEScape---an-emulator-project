#include <iostream>
#include "utils.hpp"

Logs logs;

void Logs::sendMsg(std::string msg, MSGTYPE msgType)
{
#ifdef NESCAPE_DEVKIT
    std::string msgPrefix;
    switch (msgType)
    {
    case INFO:
        msgPrefix = "INFO: ";
        break;
    case WARNING:
        msgPrefix = "WARNING: ";
        break;
    case ERROR:
        msgPrefix = "ERROR: ";
        break;
    case FATAL:
        msgPrefix = "FATAL: ";
        break;
    }
    std::cout << msgPrefix << msg << std::endl;

#endif
}
