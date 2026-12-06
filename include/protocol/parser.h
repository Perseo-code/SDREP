#pragma once
#include <stdlib.h>
#include <stdio.h>
#include "packet.h"
/* The SDREP Packet Parser */
/*
Here, we turn the buffer into a readable structure
*/

typedef enum SDREPPackType {
    TERMINAL_TYPE,
    GENERIC,
    FILE_DATA_CHUNK,
    FILE_METADATA,
    REQUEST_TYPE,
    RESPONSE_TYPE,
    SCRIPT // Not added yet.
} SDREPPackType;

typedef struct SDREPParsingResult {
    SDREPPackType type;
    union {
        struct SDREPTerminalPacket* term_pack;
        struct SDREPFilePacket* file_pack;
        struct SDREPFileDataChunk* filechunk_pack;
        struct SDREPGenericDataPacket* generic_pack;
    } structures;
} SDREPParsingResult;

SDREPParsingResult parse_packet(struct SDREPPacketHeader, uint8_t*);

struct SDREPTerminalPacket sdrep_parsing_result_to_terminal_packet(SDREPParsingResult res);