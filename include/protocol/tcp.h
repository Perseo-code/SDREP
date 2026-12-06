#pragma once
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <stdlib.h>
#include <errno.h>
#include "packet.h"
#include <stdbool.h>
#include "parser.h"
#include "error/error.h"
#ifndef PORT
#define PORT 0406
#endif

struct SDREPReceivedData {
    SDREPError return_error;
    struct SDREPPacketHeader header;
    uint8_t* payload;
};



struct SDREPReturnData {
    SDREPError error;
    ssize_t result;
};


int sdrep_client_connect(char* ipaddr);
ssize_t sdrep_send_packet(int sock, uint8_t* data, size_t data_size);
struct SDREPReceivedData sdrep_client_receive();

struct SDREPReceivedData sdrep_server(); // Listen

