#pragma once
#define _DEFAULT_SOURCE

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pty.h>
#include <sys/wait.h>

struct SDREPTerminalData {
    int master_fd;
    pid_t process_id;
};

struct SDREPTerminalData create_terminal(void);
void close_terminal(void);