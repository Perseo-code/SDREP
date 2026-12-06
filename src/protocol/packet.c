#include "packet.h"
#include <stdlib.h>

// Aux functions and macros for reading / writing bytes
void write_be(uint8_t* buffer, uint64_t val, size_t size, size_t* offset) {
    for (size_t i = 0; i < size; i++) {
        buffer[(*offset)++] = (uint8_t)(val >> ((size - 1 - i) * 8));
    }
}

uint64_t read_be(const uint8_t* buffer, size_t size, size_t* offset) {
    uint64_t val = 0;
    for (size_t i = 0; i < size; i++) {
        val = (val << 8) | buffer[(*offset)++];
    }
    return val;
}

#define PUSH_BE(buf, field, offset) write_be((buf), (field), sizeof(field), &(offset))
#define PULL_BE(buf, field, offset) ((field) = read_be((buf), sizeof(field), &(offset)))

/*
Encoding and Decoding:
- Where the program turns the structured data into numbers and characters and otherwise.
*/

uint8_t* SDREPencodeMetadataHeader(struct SDREPPacketHeader packet_header) {
    uint8_t* raw = malloc(sizeof(struct SDREPPacketHeader));
    if (!raw) return NULL;
    size_t i = 0;
    PUSH_BE(raw, packet_header.magic, i);
    PUSH_BE(raw, packet_header.version, i);
    PUSH_BE(raw, packet_header.type, i);
    PUSH_BE(raw, packet_header.flags, i);
    PUSH_BE(raw, packet_header.payload_length, i);
    return raw;
}

struct SDREPPacketHeader SDREPdecodeMetadataHeader(uint8_t* raw) {
    struct SDREPPacketHeader header = {0};
    if (!raw) return header;

    size_t i = 0;
    PULL_BE(raw, header.magic, i);
    PULL_BE(raw, header.version, i);
    PULL_BE(raw, header.type, i);
    PULL_BE(raw, header.flags, i);
    PULL_BE(raw, header.payload_length, i);

    return header;
}

bool sdrep_check_magic(uint32_t magic) {
    return (magic == DEFAULT_MAGIC);
}

uint8_t* SDREPencodeGenericPacket(struct SDREPGenericDataPacket gen_packet) {
    if (!gen_packet.data) return NULL;
    uint8_t* raw = malloc(sizeof(struct SDREPGenericDataPacket) + gen_packet.size);
    if (!raw) return NULL;

    size_t i = 0;
    PUSH_BE(raw, gen_packet.size, i);
    for (int j = 0; j < gen_packet.size; j++) {
        raw[i] = gen_packet.data[j];
        i++;
    }

    return raw;
}

struct SDREPGenericDataPacket SDREPdecodeGenericPacket(uint8_t* raw) {
    if (!raw) return (struct SDREPGenericDataPacket){};
    struct SDREPGenericDataPacket packet;

    size_t i = 0;
    PULL_BE(raw, packet.size, i);
    packet.data = malloc(packet.size);
    for (int j = 0; j < packet.size; j++) {
        packet.data[j] = raw[i];
        i++;
    }

    return packet;
}

uint8_t* SDREPencodeTerminalPacket(struct SDREPTerminalPacket term_packet) {
    if (term_packet.cmd == NULL) return NULL;
    uint8_t* raw = malloc(sizeof(struct SDREPTerminalPacket) + term_packet.cmd_size);
    if (!raw) return NULL;

    size_t i = 0;
    PUSH_BE(raw, term_packet.terminal_id, i);
    PUSH_BE(raw, term_packet.cmd_size, i);
    for (int j = 0; j < term_packet.cmd_size; j++) {
        raw[i] = term_packet.cmd[j];
        i++;
    }

    return raw;
}

struct SDREPTerminalPacket SDREPdecodeTerminalPacket(uint8_t* raw) {
    if (!raw) return (struct SDREPTerminalPacket){};
    struct SDREPTerminalPacket term_packet;

    size_t i = 0;
    PULL_BE(raw, term_packet.terminal_id, i);
    PULL_BE(raw, term_packet.cmd_size, i);
    term_packet.cmd = malloc(term_packet.cmd_size);
    for (int j = 0; j < term_packet.cmd_size; j++) {
        term_packet.cmd[j] = raw[i];
        i++;
    }

    return term_packet;
}


uint8_t* SDREPencodeFilePacket(struct SDREPFilePacket packet) {
    if (packet.filename == NULL) return NULL;
    uint8_t* raw = malloc(sizeof(struct SDREPFilePacket) + packet.file_name_size);
    if (!raw) return NULL;
    size_t i = 0;
    PUSH_BE(raw, packet.transfer_id, i);
    PUSH_BE(raw, packet.file_size, i);
    PUSH_BE(raw, packet.hash, i);
    PUSH_BE(raw, packet.file_name_size, i);
    for (int j = 0; j < packet.file_name_size; j++) {
        raw[i] = packet.filename[j];
        i++;
    }

    return raw;
}

struct SDREPFilePacket SDREPdecodeFilePacket(uint8_t* raw) {
    struct SDREPFilePacket filepacket = {0};
    if (!raw) return filepacket;

    size_t i = 0;
    PULL_BE(raw, filepacket.transfer_id, i);
    PULL_BE(raw, filepacket.file_size, i);
    for (int j = 0; j < SDREP_HASH_SIZE; j++) {
        filepacket.hash[j] = raw[i];
        i++;
    }

    PULL_BE(raw, filepacket.file_name_size, i);
    filepacket.filename = malloc(filepacket.file_name_size);
    if (filepacket.filename == NULL) return (struct SDREPFilePacket){};
    for (int j = 0; j < filepacket.file_name_size; j++) {
        filepacket.filename[j] = raw[i];
        i++;
    }

    return filepacket;
}

uint8_t* SDREPencodeFileChunkPacket(struct SDREPFileDataChunk chunk) {
    if (!chunk.content) return NULL;
    uint8_t* raw = malloc(sizeof(struct SDREPFileDataChunk) + chunk.content_size);
    if (!raw) return NULL;

    size_t i = 0;
    PUSH_BE(raw, chunk.transfer_id, i);
    PUSH_BE(raw, chunk.offset, i); 
    PUSH_BE(raw, chunk.content_size, i);
    for (int j = 0; j < chunk.content_size; j++) {
        raw[i] = chunk.content[j];
        i++;
    }
    
    return raw;
}

struct SDREPFileDataChunk SDREPdecodeFileChunkPacket(uint8_t* raw) {
    if (!raw) return (struct SDREPFileDataChunk){};
    struct SDREPFileDataChunk chunk = {0};

    size_t i = 0;
    PULL_BE(raw, chunk.transfer_id, i);
    PULL_BE(raw, chunk.offset, i);
    PULL_BE(raw, chunk.content_size, i);
    chunk.content = malloc(chunk.content_size);
    if (!chunk.content) return (struct SDREPFileDataChunk){0};
    for (int j = 0; j < chunk.content_size; j++) {
        chunk.content[j] = raw[i];
        i++;
    }

    return chunk;
}

