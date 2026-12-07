#pragma once
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <stddef.h>

typedef enum SDREPError {
    SDREP_OK,
    SDREP_PEER_CLOSED,
    SDREP_SOCKET_ERROR,
    SDREP_NULL_POINTER,
    SDREP_TOO_MUCH_DATA
} SDREPError;

void sdrep_notify_error(const char* message);