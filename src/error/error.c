#include "error/error.h"
#include "packet.h"
#include "tcp.h"
void sdrep_notify_error(const char* message, int fd) {
    size_t msg_len = strlen(message);
    perror(message);
    struct SDREPGenericDataPacket packet = {
        .size = msg_len,
        .data = message
    };

    uint8_t* raw = SDREPencodeGenericPacket(packet);
    if (!raw) return;
    
    ssize_t res = sdrep_send_packet(fd, raw, sizeof(struct SDREPGenericDataPacket) + packet.size);
    free(raw);
    if (res == -1) {
        perror("Socket error");
        return;
    }
    if (res == 0) {
        perror("Peer closed");
        return;
    }
}