#pragma once
#include <stdint.h>
#include <stdbool.h>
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

    TERMINAL_OUT,
    TERMINAL,
    TERMINAL_IN,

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

#define DEFAULT_VERSION 0x0001
#define DEFAULT_MAGIC 0x5ECDA7AF // You can change this (must be the same on server-side)
struct SDREPPacketHeader {
    uint32_t magic;
    uint16_t version;
    SDREPPacketType type;
    uint16_t flags;
    uint32_t payload_length;
};
#define HEADER_SIZE sizeof(struct SDREPPacketHeader)
#define MAX_CONTROL_MESSAGE 64 // KiB
#define MAX_DATA_CHUNK 64 // KiB
#define MAX_PAYLOAD 1 // MiB
#define MAX_BYTES_PAYLOAD MAX_PAYLOAD * 1024 * 1024

struct SDREPFileDataChunk {
    uint64_t transfer_id;
    uint64_t offset;
    uint32_t content_size;
    uint8_t* content;
};

#define SDREP_HASH_SIZE 32

struct SDREPFilePacket {
    uint64_t transfer_id;
    uint64_t file_size;
    uint8_t hash[SDREP_HASH_SIZE];
    uint16_t file_name_size;
    char* filename;
};

struct SDREPTerminalPacket {
    uint64_t terminal_id;
    uint16_t cmd_size;
    char* cmd;
};


struct SDREPGenericDataPacket {
    uint32_t size;
    uint8_t* data;
};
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

struct SDREPRequest {
    uint64_t request_id;
    SDREPRequestType request_cmd;
    char* arguments;
};

struct SDREPResponse {
    uint64_t response_id;
    SDREPRequestType request_cmd;
    uint64_t response_size;
};


struct SDREPFullPacket {
    struct SDREPPacketHeader packet_header;
    union {
        struct SDREPFilePacket* file_packet;
        struct SDREPFileDataChunk* chunk_packet;
        struct SDREPTerminalPacket* term_packet;
        struct SDREPGenericDataPacket* gen_packet;
    } payload;
};

// First of all, the header
uint8_t* SDREPencodeMetadataHeader(struct SDREPPacketHeader);
struct SDREPPacketHeader SDREPdecodeMetadataHeader(uint8_t*);
bool sdrep_check_magic(uint32_t magic);
// Generic data
uint8_t* SDREPencodeGenericPacket(struct SDREPGenericDataPacket);
struct SDREPGenericDataPacket SDREPdecodeGenericPacket(uint8_t*);

// Then the terminal
uint8_t* SDREPencodeTerminalPacket(struct SDREPTerminalPacket);
struct SDREPTerminalPacket SDREPdecodeTerminalPacket(uint8_t*);

// Then files
uint8_t* SDREPencodeFilePacket(struct SDREPFilePacket);
struct SDREPFilePacket SDREPdecodeFilePacket(uint8_t*);
uint8_t* SDREPencodeFileChunkPacket(struct SDREPFileDataChunk);
struct SDREPFileDataChunk SDREPdecodeFileChunkPacket(uint8_t*);