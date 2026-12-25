#include <cstdlib>
#include <cstdint>
#include <iostream>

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
};

extern Logs logs;