#include <iostream>
#include "utils.hpp"
#include <fstream>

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

void Logs::printAppInfo()
{
#ifdef NESCAPE_DEVKIT
    std::string text;
    std::ifstream Info("info.txt");

    if (!Info.is_open())
        sendMsg("info.txt can't be opened!", FATAL);

    while (getline(Info, text))
        std::cout << text << '\n';

    Info.close();
#endif
}
