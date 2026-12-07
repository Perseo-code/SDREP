#pragma once
#define _DEFAULT_SOURCE

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pty.h>
#include <sys/wait.h>
#include "packet.h"


pid_t create_terminal(int fd);
void close_terminal(void);