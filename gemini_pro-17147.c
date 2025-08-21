//GEMINI-pro DATASET v1.0 Category: System administration ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <signal.h>
#include <errno.h>

#define BUF_SIZE 4096

void sigio_handler(int signo) {
    int fd;
    char buf[BUF_SIZE];
    ssize_t n;

    fd = open("/proc/uptime", O_RDONLY);
    if (fd == -1) {
        perror("open");
        exit(EXIT_FAILURE);
    }

    while (1) {
        n = read(fd, buf, BUF_SIZE);
        if (n == -1) {
            if (errno == EINTR) {
                continue;
            } else {
                perror("read");
                exit(EXIT_FAILURE);
            }
        } else if (n == 0) {
            break;
        } else {
            write(STDOUT_FILENO, buf, n);
        }
    }

    close(fd);
}

int main(void) {
    struct sigaction sa;

    sa.sa_handler = sigio_handler;
    sa.sa_flags = SA_RESTART;
    sigemptyset(&sa.sa_mask);

    if (sigaction(SIGIO, &sa, NULL) == -1) {
        perror("sigaction");
        exit(EXIT_FAILURE);
    }

    fcntl(STDIN_FILENO, F_SETFL, O_ASYNC);
    fcntl(STDIN_FILENO, F_SETOWN, getpid());

    while (1) {
        pause();
    }

    return EXIT_SUCCESS;
}