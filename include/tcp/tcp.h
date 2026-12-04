#pragma once
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#ifndef PORT
#define PORT 0406
#endif

typedef enum SDREPTCPErr {
    SUCCESS,
    ERROR
} SDREPTCPErr;

SDREPTCPErr sdrep_client(char* ip_addr); // Send
SDREPTCPErr sdrep_server(); // Listen

