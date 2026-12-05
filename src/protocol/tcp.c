#include "tcp.h"



struct SDREPServerData sdrep_server() {
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == -1) {
        perror("Failed to create socket");
        return (struct SDREPServerData){};
    }

    struct sockaddr_in address = {
        .sin_family = AF_INET,
        .sin_port = htons(PORT),
        .sin_addr.s_addr = INADDR_ANY
    };

    if (bind(server_fd, (struct sockaddr*)&address, sizeof(address)) == -1) {
        perror("Unable to bind");
        close(server_fd);
        return (struct SDREPServerData){};
    }

    if (listen(server_fd, 5)) {
        perror("Error when listening in port");
        close(server_fd);
        return (struct SDREPServerData){};
    }

    int client_fd = accept(server_fd, NULL, NULL);
    if (client_fd == -1) {
        perror("Error when accepting the client");
        close(server_fd);
        return (struct SDREPServerData){};
    }

    uint8_t* data = malloc(sizeof(struct SDREPPacketHeader));

    ssize_t received = recv(client_fd, data, sizeof(struct SDREPPacketHeader), 0);
    if (received == -1) {
        perror("Failed to receive data");
        close(client_fd);
        close(server_fd);
        return (struct SDREPServerData){};
    }

    struct SDREPPacketHeader structured_data = decodeMetadataHeader(data);
    free(data);
    if (structured_data.payload_length > MAX_BYTES_PAYLOAD) return (struct SDREPServerData){};
    data = malloc(structured_data.payload_length);
    received = recv(client_fd, data, structured_data.payload_length, 0);
    if (received == -1) {
        perror("Failed to receive data");
        close(client_fd);
        close(server_fd);
        return (struct SDREPServerData){};
    }
    if (received == 0) {
        printf("Peer closed");
        close(server_fd);
        close(client_fd);
        return (struct SDREPServerData){};
    }

    struct SDREPServerData rs = {
        .header = &structured_data,
        .payload = data
    };

    return rs;
}

struct SDREPClientData sdrep_client(char* ipaddr) {
    if (!ipaddr) return (struct SDREPClientData){};

    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        perror("Failed to create socket");
        return (struct SDREPClientData){};
    }

    struct sockaddr_in server = {
        .sin_family = AF_INET,
        .sin_port = htons(PORT)
    };

    inet_pton(AF_INET, ipaddr, &server.sin_addr);

    if (connect(sock, (struct sockaddr*)&server, sizeof(server)) == -1) {
        perror("Error when trying to connect to target server");
        close(sock);
        return (struct SDREPClientData){};
    }


}