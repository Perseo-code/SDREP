#include "tcp.h"

SDREPTCPErr sdrep_client(char* ip_addr) {
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == -1) {
        perror("Failed to create socket");
        return ERROR;
    }

    struct sockaddr_in address = {
        .sin_family = AF_INET,
        .sin_port = htons(PORT),
        .sin_addr.s_addr = INADDR_ANY
    };

    if (bind(server_fd, (struct sockaddr*)&address, sizeof(address)) == -1) {
        perror("Unable to bind");
        close(server_fd);
        return ERROR;
    }

    if (listen(server_fd, 5)) {
        perror("Error when listening in port");
        close(server_fd);
        return ERROR;
    }

    int client_fd = accept(server_fd, NULL, NULL);
    if (client_fd == -1) {
        perror("Error when accepting the client");
        close(server_fd);
        return ERROR;
    }

    uint8_t* 
}