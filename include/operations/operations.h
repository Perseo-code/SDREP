#pragma once
#include "parser.h"
#include "packet.h"
struct SDREPOperations {
    SDREPPacketType type;
    void (*ins)();
};


