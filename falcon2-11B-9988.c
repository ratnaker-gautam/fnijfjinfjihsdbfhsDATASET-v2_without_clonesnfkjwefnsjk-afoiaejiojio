//Falcon2-11B DATASET v1.0 Category: Smart home automation ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <string.h>
#include <signal.h>

#define PORT "/dev/ttyUSB0"

void handle_sigint(int sig) {
    printf("Interrupted by Ctrl+C, exiting...\n");
    exit(0);
}

void handle_signal(int sig) {
    switch (sig) {
        case SIGINT:
            handle_sigint(sig);
            break;
        default:
            printf("Received signal %d, exiting...\n", sig);
            exit(0);
    }
}

int main(int argc, char *argv[]) {
    struct sigaction sa;
    sa.sa_handler = handle_signal;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = SA_RESTART;
    if (sigaction(SIGINT, &sa, NULL) == -1) {
        perror("sigaction");
        exit(1);
    }

    int fd = open(PORT, O_RDWR | O_NOCTTY | O_SYNC);
    if (fd == -1) {
        perror("open");
        exit(1);
    }

    char buffer[256];
    while (1) {
        if (read(fd, buffer, sizeof(buffer)) == -1) {
            perror("read");
            exit(1);
        }
        printf("%s", buffer);
        if (write(fd, "OK\n", sizeof("OK\n")) == -1) {
            perror("write");
            exit(1);
        }
    }

    close(fd);
    return 0;
}