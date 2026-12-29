#pragma once
#include <iostream>
#include <string>

enum MSGTYPE
{
    INFO,
    WARNING,
    ERROR,
    FATAL
};

class Logs
{
public:
    void sendMsg(std::string msg, MSGTYPE msgType);

    template <typename... Args>
    void sendMsgVar(std::string msg, MSGTYPE msgType, Args &&...args);

    void printAppInfo();
};

extern Logs logs;

#include "utils.tpp"