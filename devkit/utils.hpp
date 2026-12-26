#pragma once
#include <iostream>
#include <string>

// TODO:
//  System config
//  CPU,PPU dumps
//  FPS Count dumps
//  Current Config settings
//  Debug layers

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