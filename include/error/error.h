#pragma once
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <string.h>

typedef enum SDREPError {
    SDREP_OK,
    SDREP_PEER_CLOSED,
    SDREP_SOCKET_ERROR,
    SDREP_NULL_POINTER,
    SDREP_TOO_MUCH_DATA
} SDREPError;

