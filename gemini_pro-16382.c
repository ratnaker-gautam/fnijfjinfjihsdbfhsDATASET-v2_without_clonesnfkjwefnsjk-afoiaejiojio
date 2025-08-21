//GEMINI-pro DATASET v1.0 Category: Encryption ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/epoll.h>

#define MAX_EVENTS 10

int main(int argc, char **argv) {
    if (argc < 3) {
        fprintf(stderr, "Usage: %s <input file> <output file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    int input_fd = open(argv[1], O_RDONLY);
    if (input_fd == -1) {
        perror("open");
        return EXIT_FAILURE;
    }

    int output_fd = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (output_fd == -1) {
        perror("open");
        return EXIT_FAILURE;
    }

    int epoll_fd = epoll_create1(0);
    if (epoll_fd == -1) {
        perror("epoll_create1");
        return EXIT_FAILURE;
    }

    struct epoll_event event;
    event.events = EPOLLIN;
    event.data.fd = input_fd;
    if (epoll_ctl(epoll_fd, EPOLL_CTL_ADD, input_fd, &event) == -1) {
        perror("epoll_ctl");
        return EXIT_FAILURE;
    }

    event.events = EPOLLOUT;
    event.data.fd = output_fd;
    if (epoll_ctl(epoll_fd, EPOLL_CTL_ADD, output_fd, &event) == -1) {
        perror("epoll_ctl");
        return EXIT_FAILURE;
    }

    char buffer[4096];
    while (1) {
        int nfds = epoll_wait(epoll_fd, &event, MAX_EVENTS, -1);
        if (nfds == -1) {
            perror("epoll_wait");
            return EXIT_FAILURE;
        }

        for (int i = 0; i < nfds; i++) {
            if (event.data.fd == input_fd) {
                int nread = read(input_fd, buffer, sizeof(buffer));
                if (nread == 0) {
                    event.events = EPOLLOUT;
                    event.data.fd = output_fd;
                    if (epoll_ctl(epoll_fd, EPOLL_CTL_MOD, output_fd, &event) == -1) {
                        perror("epoll_ctl");
                        return EXIT_FAILURE;
                    }
                } else if (nread == -1) {
                    perror("read");
                    return EXIT_FAILURE;
                } else {
                    event.events = EPOLLOUT;
                    event.data.fd = output_fd;
                    if (epoll_ctl(epoll_fd, EPOLL_CTL_MOD, output_fd, &event) == -1) {
                        perror("epoll_ctl");
                        return EXIT_FAILURE;
                    }

                    memcpy(buffer + nread, "\n", 1);
                    nread++;

                    int nwritten = write(output_fd, buffer, nread);
                    if (nwritten == -1) {
                        perror("write");
                        return EXIT_FAILURE;
                    }
                }
            } else if (event.data.fd == output_fd) {
                int nwritten = write(output_fd, buffer, strlen(buffer));
                if (nwritten == -1) {
                    perror("write");
                    return EXIT_FAILURE;
                }

                memset(buffer, 0, sizeof(buffer));

                event.events = EPOLLIN;
                event.data.fd = input_fd;
                if (epoll_ctl(epoll_fd, EPOLL_CTL_MOD, input_fd, &event) == -1) {
                    perror("epoll_ctl");
                    return EXIT_FAILURE;
                }
            }
        }
    }

    close(input_fd);
    close(output_fd);
    close(epoll_fd);

    return EXIT_SUCCESS;
}