#pragma once
#include <stdint.h>
#include "types.h"
typedef enum SDREPPacketType : uint16_t {
    HELLO,
    AUTH_REQUEST,
    AUTH_RESPONSE,
    AUTH_FAILURE,
    DISCONNECT,
    PING,
    PONG,

    FILE_UPLOAD_BEGIN,
    FILE_UPLOAD_DATA,
    FILE_UPLOAD_END,

    FILE_DOWNLOAD_BEGIN,
    FILE_DOWNLOAD_DATA,
    FILE_DOWNLOAD_END,
    FILE_DOWNLOAD_ABORT,

    REQUEST,
    RESPONSE,
    REQUEST_CANCEL,

    SCRIPT_SUBMIT,
    SCRIPT_ACCEPTED,
    SCRIPT_OUTPUT,
    SCRIPT_ERROR_OUTPUT,
    SCRIPT_EXIT,
    SCRIPT_CANCEL,

    ERROR,
    UNSUPPORTED
} SDREPPacketType;

#define HEADER_SIZE 14

typedef struct SDREPPacketHeader {
    uint32_t magic;
    uint16_t version;
    SDREPPacketType type;
    uint16_t flags;
    uint32_t payload_length;
} SDREPPacketHeader;

#define MAX_CONTROL_MESSAGE 64 // KiB
#define MAX_DATA_CHUNK 64 // KiB
#define MAX_MESSAGE 1 // MiB


typedef struct SDREPFileDataChunk {
    uint64_t transfer_id;
    uint8_t* content;
    uint32_t content_size;
    uint64_t offset;
} SDREPFileDataChunk;

typedef struct SDREPFilePacket {
    uint64_t transfer_id;
    uint64_t file_size;
    uint8_t hash[32];
    uint16_t file_name_size;
    char* filename;
} SDREPFilePacket;

typedef enum SDREPRequestType : uint8_t {
    SYSTEM_INFO,
    GET_SERVER_IP,
    GET_CLIENT_IP,
    SPEED,
    SEE_PERMISSIONS,

} SDREPRequestType;

typedef struct SDREPRequest {
    uint64_t request_id;
    SDREPRequestType request_cmd;
    char* arguments;
} SDREPRequest;

typedef struct SDREPResponse {
    uint64_t response_id;
    SDREPRequestType request_cmd;
    uint64_t response_size;
    SDREPValue payload_value;
} SDREPResponse;