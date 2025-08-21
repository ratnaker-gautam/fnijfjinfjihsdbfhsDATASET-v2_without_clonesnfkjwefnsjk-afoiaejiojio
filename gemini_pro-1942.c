//GEMINI-pro DATASET v1.0 Category: Temperature monitor ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <poll.h>

int main(int argc, char **argv) {
    int fd;
    struct pollfd pfd;

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <temperature-file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    fd = open(argv[1], O_RDONLY);
    if (fd == -1) {
        perror("open");
        return EXIT_FAILURE;
    }

    pfd.fd = fd;
    pfd.events = POLLIN;

    while (1) {
        int ret = poll(&pfd, 1, -1);
        if (ret == -1) {
            perror("poll");
            close(fd);
            return EXIT_FAILURE;
        } else if (ret == 0) {
            // Timeout
            continue;
        } else if (pfd.revents & POLLIN) {
            char buf[1024];
            int n = read(fd, buf, sizeof(buf));
            if (n == -1) {
                perror("read");
                close(fd);
                return EXIT_FAILURE;
            }

            // Process the temperature data here...

        }
    }

    close(fd);
    return EXIT_SUCCESS;
}