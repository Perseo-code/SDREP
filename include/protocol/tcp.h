#pragma once
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <stdlib.h>
#include <errno.h>
#include "packet.h"
#include "parser.h"
#ifndef PORT
#define PORT 0406
#endif

struct SDREPReceivedData {
    struct SDREPPacketHeader* header;
    uint8_t* payload;
};

int sdrep_client_connect(char* ipaddr);
void sdrep_client_send(int sock, uint8_t* data, size_t data_size);
struct SDREPReceivedData sdrep_client_receive();

struct SDREPReceivedData sdrep_server(); // Listen

