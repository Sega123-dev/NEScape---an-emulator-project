template <typename... Args>
#include "utils.hpp"

void Logs::sendMsgVar(std::string msg, MSGTYPE msgType, Args &&...args)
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

    std::cout << msgPrefix << msg;
    (std::cout << ... << args);
    std::cout << '\n';
#endif
}
