#include "terminal.h"
#include "tcp.h"

uint64_t terminal_id_count = 0;

uint64_t generate_terminal_id() {
    return terminal_id_count++;
}

#define SDREP_MAX_TERM_OUTPUT_SIZE 4096

pid_t create_terminal(int fd) {
    int master_fd;
    pid_t pid = forkpty(&master_fd, NULL, NULL, NULL);
    if (pid == -1) {
        perror("Couldn't create terminal process");
        return -1;
    }

    if (pid == 0) {
        execl("/bin/bash", "bash", "-i", NULL);
        perror("Unable to execute bash in the server");
        exit(-1);
    }

    struct SDREPTerminalPacket term_pack = {
        .terminal_id = generate_terminal_id(),
        .cmd_size = 0,
        .cmd = malloc(SDREP_MAX_TERM_OUTPUT_SIZE)
    };

    while (1) {
        ssize_t n = read(master_fd, term_pack.cmd, SDREP_MAX_TERM_OUTPUT_SIZE);
        if (n <= 0) break;
        if (n > 0) {
            struct SDREPPacketHeader header = {
                .magic = DEFAULT_MAGIC,
                .type = TERMINAL,
                .version = DEFAULT_VERSION,
                .payload_length = sizeof(struct SDREPTerminalPacket) + n,
            };
            term_pack.cmd_size = n;
            size_t total_size = HEADER_SIZE + sizeof(struct SDREPTerminalPacket) + n;
            uint8_t* raw_packet = malloc(total_size);
            uint8_t* raw_header = SDREPencodeMetadataHeader(header);
            uint8_t* raw_term_packet = SDREPencodeTerminalPacket(term_pack);
            if (!raw_packet || !raw_header || !raw_term_packet) return;
            memcpy(raw_packet, raw_header, HEADER_SIZE);
            memcpy(raw_packet + HEADER_SIZE, raw_term_packet, sizeof(struct SDREPTerminalPacket) + n);
            free(raw_header);
            free(raw_term_packet);
            ssize_t res = sdrep_send_packet(fd, raw_packet, total_size);
            free(raw_packet);
            if (res == -1) {
                perror("Socket error");
                return -1;
            }
            if (res == 0) {
                perror("Peer closed");
                return 0;
            }
        }
        
    }

    return pid;
}