#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "sdrep.h"

int main(int argc, char* argv[]) {
    int opt;

    char* domain = NULL;
    char* user = NULL;

    while ((opt = getopt(argc, argv, "d:u:vh"))) {
        switch (opt) {
            case 'd':
                domain = optarg;
                break;
            case 'u':
                user = optarg;
                break;
            case 'v':
                printf("Version 0.0.1: BGFR (Before github's first release)\n");
                break;
            case 'h':
                printf("Use: sdrep -u <username> -d <domain>\n");
                printf("Other options: \n");
                printf("[-v] - Show the installed version\n");
                printf("[-h] - Show this message\n");
                return 0;
            case '?':
                printf("Option does not exist\n");
                return 0;
        }
    }

    if (!domain || !user) {
        perror("Error: No user or domain specified");
        printf("Use: sdrep -u <username> -d <domain/ip> \n");
        printf("Example: sdrep -u im_very_cool -d 192.168.1.10 \n");
        return 1;
    }

    return 0;
}