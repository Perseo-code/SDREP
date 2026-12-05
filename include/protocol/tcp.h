#pragma once
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <stdlib.h>
#include "packet.h"
#include "parser.h"
#ifndef PORT
#define PORT 0406
#endif

struct SDREPServerData {
    struct SDREPPacketHeader* header;
    uint8_t* payload;
};

struct SDREPClientData {

};

struct SDREPClientData sdrep_client(char* ip_addr); // Send
struct SDREPServerData sdrep_server(); // Listen

