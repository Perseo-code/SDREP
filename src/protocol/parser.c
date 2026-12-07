#include "parser.h"

SDREPParsingResult parse_packet(struct SDREPPacketHeader packet_header, uint8_t* packet) {
    SDREPParsingResult result;
    switch (packet_header.type) {
        case FILE_UPLOAD_BEGIN:
        case FILE_UPLOAD_END:
        case FILE_DOWNLOAD_BEGIN:
        case FILE_DOWNLOAD_ABORT:
        case FILE_DOWNLOAD_END:
            result.type = FILE_METADATA;
            result.structures.file_pack = malloc(packet_header.payload_length);
            *result.structures.file_pack = SDREPdecodeFilePacket(packet);
            break;
        case FILE_UPLOAD_DATA:
        case FILE_DOWNLOAD_DATA:
            result.type = FILE_DATA_CHUNK;
            result.structures.filechunk_pack = malloc(packet_header.payload_length);
            *result.structures.filechunk_pack = SDREPdecodeFileChunkPacket(packet);
            break;
        case TERMINAL:
            result.type = TERMINAL_TYPE;
            result.structures.term_pack = malloc(packet_header.payload_length);
            *result.structures.term_pack = SDREPdecodeTerminalPacket(packet);
            break;
        case TERMINAL_IN:
        case TERMINAL_OUT:
        case HELLO:
            result.type = GENERIC;
            result.structures.generic_pack = malloc(packet_header.payload_length);
            *result.structures.generic_pack = SDREPdecodeGenericPacket(packet);
        default:
            perror("Functionality still on development or corrupted packet");
            return;
    }

    return result;
}

struct SDREPTerminalPacket* sdrep_parsing_result_to_terminal_packet(SDREPParsingResult res) {
    if (res.type != TERMINAL_TYPE) return NULL;
    return res.structures.term_pack;
}