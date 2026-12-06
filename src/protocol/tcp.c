#include "tcp.h"


struct SDREPReturnData receive(int sock, uint8_t* buffer, size_t expected_size, int _flags) {
    size_t received_in_total = 0;
    while (received_in_total < expected_size) {
        ssize_t received = recv(sock, buffer + received_in_total, expected_size - received_in_total, _flags);

        if (received == 0) return (struct SDREPReturnData){.error = SDREP_PEER_CLOSED, .result = received_in_total};
        if (received == -1) {
            if (errno == EINTR)
                continue;
            return (struct SDREPReturnData){.error = SDREP_SOCKET_ERROR, .result = -1};
        }
        received_in_total += received;
    }

    return (struct SDREPReturnData){.error = SDREP_OK, .result = received_in_total};
}

ssize_t deliver(int fd, uint8_t* data, size_t data_size) {
    size_t sent_in_total = 0;
    while (sent_in_total < data_size) {
        ssize_t sent = send(fd, data + sent_in_total, data_size - sent_in_total, 0);

        if (sent == 0) return 0;
        if (sent == -1) {
            if (errno == EINTR)
                continue;
            return -1;
        }
        sent_in_total += sent;
    }

    return sent_in_total;
}

int sdrep_server_start() {
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == -1) {
        perror("Failed to create socket");
        return -1;
    }

    struct sockaddr_in address = {
        .sin_family = AF_INET,
        .sin_port = htons(PORT),
        .sin_addr.s_addr = INADDR_ANY
    };

    if (bind(server_fd, (struct sockaddr*)&address, sizeof(address)) == -1) {
        perror("Unable to bind");
        close(server_fd);
        return -1;
    }
    return server_fd;
}

int listen_sdrep_server(int server_fd) {
    if (listen(server_fd, 5) == -1) {
        perror("Error when listening in port");
        close(server_fd);
        return -1;
    }

    int client_fd = accept(server_fd, NULL, NULL);
    if (client_fd == -1) {
        perror("Error when accepting the client");
        close(server_fd);
        return -1;
    }

    return client_fd;
}

int sdrep_client_connect(char* ipaddr) {
    if (!ipaddr) return -1;

    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        perror("Failed to create socket");
        return -1;
    }

    struct sockaddr_in server = {
        .sin_family = AF_INET,
        .sin_port = htons(PORT)
    };

    inet_pton(AF_INET, ipaddr, &server.sin_addr);
    if (connect(sock, (struct sockaddr*)&server, sizeof(server)) == -1) {
        perror("Error when trying to connect to target server");
        close(sock);
        return -1;
    }

    return sock;
}

ssize_t sdrep_send_packet(int sock, uint8_t* data, size_t data_size) {
    if (sock == -1) return -1;
    if (data == NULL) return -1;
    ssize_t delivered = deliver(sock, data, data_size);
    if (delivered == 0) {perror("Connection interrupted (Peer closed)"); return 0;}
    if (delivered == -1) {perror("Failed to deliver packet correctly"); return -1;}
    return delivered;
}

struct SDREPReceivedData sdrep_receive(int fd) {
    uint8_t* buffer = malloc(HEADER_SIZE);
    if (!buffer) return (struct SDREPReceivedData){0};
    struct SDREPReturnData received = receive(fd, buffer, HEADER_SIZE, 0);
    if (received.error == SDREP_SOCKET_ERROR) {
        perror("Error when receiving data");
        free(buffer);
        return (struct SDREPReceivedData){.return_error = SDREP_SOCKET_ERROR};
    }
    if (received.error == SDREP_PEER_CLOSED && received.result != 0) {
        perror("Connection Interrupted when trying to receive data");
        free(buffer);
        return (struct SDREPReceivedData){.return_error = SDREP_PEER_CLOSED};
    }
    if (received.error == SDREP_PEER_CLOSED) {
        perror("Connection closed (Peer closed)");
        free(buffer);
        return (struct SDREPReceivedData){.return_error = SDREP_PEER_CLOSED};
    }
    struct SDREPPacketHeader header = SDREPdecodeMetadataHeader(buffer);
    free(buffer);
    if (header.payload_length > MAX_BYTES_PAYLOAD) return (struct SDREPReceivedData){.return_error = SDREP_TOO_MUCH_DATA};
    if (header.payload_length == 0) {
        return (struct SDREPReceivedData){
            .header = header,
            .payload = NULL,
            .return_error = SDREP_OK
        };
    }
    buffer = malloc(header.payload_length);
    if (!buffer) return (struct SDREPReceivedData){.return_error = SDREP_NULL_POINTER};
    received = receive(fd, buffer, header.payload_length, 0);
    if (received.error == SDREP_SOCKET_ERROR) {
        perror("Error when receiving data");
        free(buffer);
        return (struct SDREPReceivedData){.return_error = SDREP_SOCKET_ERROR};
    }
    
    if (received.error == SDREP_PEER_CLOSED && received.result != 0) {
        perror("Connection interrupted when trying to receive data");
        free(buffer);
        return (struct SDREPReceivedData){.return_error = SDREP_PEER_CLOSED};
    }

    if (received.error == SDREP_PEER_CLOSED) {
        perror("Connection closed (Peer closed)");
        free(buffer);
        return (struct SDREPReceivedData){.return_error = SDREP_PEER_CLOSED};
    }

    struct SDREPReceivedData received_data = {
        .return_error = SDREP_OK,
        .header = header,
        .payload = buffer
    };

    return received_data;
}