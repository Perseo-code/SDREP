#pragma once
#include <stdint.h>
typedef enum SDREPPacketType : uint8_t {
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
    uint64_t offset;
    uint32_t content_size;
    uint8_t* content;
} SDREPFileDataChunk;

#define SDREP_HASH_SIZE 32

typedef struct SDREPFilePacket {
    uint64_t transfer_id;
    uint64_t file_size;
    uint8_t hash[SDREP_HASH_SIZE];
    uint16_t file_name_size;
    char* filename;
} SDREPFilePacket;

typedef struct SDREPTerminalPacket {
    uint64_t terminal_id;
    uint16_t cmd_size;
    char* cmd;
} SDREPTerminalPacket;

typedef enum SDREPRequestQuery : uint8_t {
    GET_SYSTEM_INFO,
    GET_NETWORK_INFO,
    GET_CONNECTION_INFO,
    GET_LATENCY,
    GET_PERMISSIONS,
    LIST_SERVICES,
    GET_SERVICE_STATUS
} SDREPRequestQuery;

typedef enum SDREPRequestAction : uint8_t {
    START_SERVICE,
    STOP_SERVICE,
    RESTART_SERVICE
} SDREPRequestAction;

typedef enum SDREPRequestType : uint8_t {
    QUERY,
    ACTION,
    EVENT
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
} SDREPResponse;

// First of all, the header
uint8_t* encodeMetadataHeader(SDREPPacketHeader);
SDREPPacketHeader decodeMetadataHeader(uint8_t*);

// Then the terminal
uint8_t* encodeTerminalPacket(SDREPTerminalPacket);
SDREPTerminalPacket decodeTerminalPacket(uint8_t*);

// Then files
uint8_t* encodeFilePacket(SDREPFilePacket);
SDREPFilePacket decodeFilePacket(uint8_t*);
uint8_t* encodeFileChunkPacket(SDREPFileDataChunk);
SDREPFileDataChunk decodeFileChunkPacket(uint8_t*);