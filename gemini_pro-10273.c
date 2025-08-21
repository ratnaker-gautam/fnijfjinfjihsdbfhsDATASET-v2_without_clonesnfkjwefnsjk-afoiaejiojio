//GEMINI-pro DATASET v1.0 Category: System administration ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>
#include <signal.h>

#define BUF_SIZE 4096

static void sighandler(int sig)
{
    fprintf(stderr, "Caught signal %d\n", sig);
    exit(EXIT_SUCCESS);
}

int main(int argc, char *argv[])
{
    int fd, ret;
    char buf[BUF_SIZE];
    struct sigaction sa;

    // Register signal handler
    memset(&sa, 0, sizeof(sa));
    sa.sa_handler = sighandler;
    sa.sa_flags = SA_RESTART;
    if (sigaction(SIGINT, &sa, NULL) == -1) {
        perror("sigaction");
        exit(EXIT_FAILURE);
    }

    // Open file
    fd = open(argv[1], O_RDONLY);
    if (fd == -1) {
        perror("open");
        exit(EXIT_FAILURE);
    }

    // Read file
    while ((ret = read(fd, buf, BUF_SIZE)) > 0) {
        // Write data to stdout
        if (write(STDOUT_FILENO, buf, ret) == -1) {
            perror("write");
            exit(EXIT_FAILURE);
        }
    }
    if (ret == -1) {
        perror("read");
        exit(EXIT_FAILURE);
    }

    // Close file
    if (close(fd) == -1) {
        perror("close");
        exit(EXIT_FAILURE);
    }

    return EXIT_SUCCESS;
}