#include "tcp.h"


ssize_t receive(int sock, uint8_t* buffer, size_t expected_size, int _flags) {
    size_t received_in_total = 0;
    while (received_in_total < expected_size) {
        ssize_t received = recv(sock, buffer, expected_size, _flags);

        if (received == 0) return 0;
        if (received == -1) {
            if (errno == EINTR)
                continue;
            return -1;
        }
        received_in_total += received;
    }

    return received_in_total;
}


struct SDREPReceivedData sdrep_server() {
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == -1) {
        perror("Failed to create socket");
        return (struct SDREPReceivedData){};
    }

    struct sockaddr_in address = {
        .sin_family = AF_INET,
        .sin_port = htons(PORT),
        .sin_addr.s_addr = INADDR_ANY
    };

    if (bind(server_fd, (struct sockaddr*)&address, sizeof(address)) == -1) {
        perror("Unable to bind");
        close(server_fd);
        return (struct SDREPReceivedData){};
    }

    if (listen(server_fd, 5)) {
        perror("Error when listening in port");
        close(server_fd);
        return (struct SDREPReceivedData){};
    }

    int client_fd = accept(server_fd, NULL, NULL);
    if (client_fd == -1) {
        perror("Error when accepting the client");
        close(server_fd);
        return (struct SDREPReceivedData){};
    }

    uint8_t* data = malloc(sizeof(struct SDREPPacketHeader));

    ssize_t received = recv(client_fd, data, sizeof(struct SDREPPacketHeader), 0);
    if (received == -1) {
        perror("Failed to receive data");
        close(client_fd);
        close(server_fd);
        return (struct SDREPReceivedData){};
    }

    struct SDREPPacketHeader structured_data = decodeMetadataHeader(data);
    free(data);
    if (structured_data.payload_length > MAX_BYTES_PAYLOAD) return (struct SDREPReceivedData){};
    uint8_t* data_temp = malloc(structured_data.payload_length);
    received = receive(client_fd, data_temp, structured_data.payload_length + HEADER_SIZE, 0);
    if (received == -1) {
        perror("Failed to receive data");
        close(client_fd);
        close(server_fd);
        return (struct SDREPReceivedData){};
    }
    if (received == 0) {
        printf("Peer closed");
        close(server_fd);
        close(client_fd);
        return (struct SDREPReceivedData){};
    }

    data = malloc(structured_data.payload_length);
    memcpy(data, data_temp + HEADER_SIZE, structured_data.payload_length);
    free(data_temp);
    struct SDREPReceivedData rs = {
        .header = &structured_data,
        .payload = data
    };

    return rs;
}

void sdrep_server_disconnect(int server_fd, int client_fd) {
    close(server_fd);
    close(client_fd);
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

void sdrep_client_send(int sock, uint8_t* data, size_t data_size) {
    if (sock == -1) return;
    if (data == NULL) return;
    send(sock, data, data_size, 0);
}

void sderp_client_disconnect(int sock) {
    close(sock);
}

struct SDREPReceivedData sdrep_client_receive(int sock) {
    uint8_t* buffer = malloc(sizeof(HEADER_SIZE));
    if (recv(sock, buffer, HEADER_SIZE, 0) == -1) {
        perror("Error when receiving data");
        close(sock);
        return (struct SDREPReceivedData){};
    }
    
    struct SDREPPacketHeader header = decodeMetadataHeader(buffer);
    free(buffer);
    if (header.payload_length > MAX_BYTES_PAYLOAD) return (struct SDREPReceivedData){};
    uint8_t* temp_buffer = malloc(header.payload_length + HEADER_SIZE);
    ssize_t received = receive(sock, temp_buffer, header.payload_length, 0);
    if (received == -1) {
        perror("Error when receiving data");
        close(sock);
        return (struct SDREPReceivedData){};
    }
    
    if (received == 0) {
        printf("Connection closed when trying to received data");
        close(sock);
        return (struct SDREPReceivedData){0};
    }
    buffer = malloc(header.payload_length);
    memcpy(buffer, temp_buffer + HEADER_SIZE, header.payload_length);
    free(temp_buffer);

    struct SDREPReceivedData received_data = {
        .header = &header,
        .payload = buffer
    };

    return received_data;
}