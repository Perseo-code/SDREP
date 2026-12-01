#pragma once
#include <stdint.h>

typedef enum SDERPPacketType : uint16_t {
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
} SDERPPacketType;

#define HEADER_SIZE 24

typedef struct SDERPPacketHeader {
    uint32_t magic;
    uint16_t version;
    SDERPPacketType type;
    uint16_t flags;
    uint16_t reserved;
    uint32_t payload_length;
    uint64_t request_id;
} SDERPPacketHeader;

#define MAX_CONTROL_MESSAGE 64 // KiB
#define MAX_DATA_CHUNK 64 // KiB
#define MAX_MESSAGE 1 // MiB


typedef struct SDERPFileDataChunk {
    uint64_t transfer_id;
    uint8_t* content;
    uint32_t content_size;
    uint64_t offset;
} SDERPFileDataChunk;

typedef struct SDERPFilePacket {
    uint64_t transfer_id;
    uint64_t file_size;
    uint8_t hash[32];
    uint16_t file_name_size;
    char* filename;
} SDERPFilePacket;