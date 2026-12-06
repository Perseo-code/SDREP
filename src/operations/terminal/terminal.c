#include "terminal.h"

struct SDREPTerminalData create_terminal() {
    int master_fd;
    pid_t pid = forkpty(&master_fd, NULL, NULL, NULL);

    if (pid == -1) {
        perror("Couldn't create terminal process");
        return (struct SDREPTerminalData){};
    }

    if (pid == 0) {
        execl("/bin/bash", "bash", "-i", NULL);
        perror("Unable to execute bash in the server");
        exit(1);
    }

    char buffer[4096];

    while (1) {
        ssize_t n = read(master_fd, buffer, sizeof(buffer));
        if (n <= 0) break;
        
    }
}