//GEMINI-pro DATASET v1.0 Category: Performance-Critical Component ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/epoll.h>
#include <sys/timerfd.h>
#include <netinet/in.h>

#define MAX_EVENTS 10

int main() {
    int epoll_fd = epoll_create1(0);
    if (epoll_fd == -1) {
        perror("epoll_create1");
        return EXIT_FAILURE;
    }

    int timer_fd = timerfd_create(CLOCK_MONOTONIC, 0);
    if (timer_fd == -1) {
        perror("timerfd_create");
        return EXIT_FAILURE;
    }

    struct epoll_event event;
    memset(&event, 0, sizeof(event));
    event.events = EPOLLIN | EPOLLRDHUP;
    event.data.fd = timer_fd;
    if (epoll_ctl(epoll_fd, EPOLL_CTL_ADD, timer_fd, &event) == -1) {
        perror("epoll_ctl");
        return EXIT_FAILURE;
    }

    struct timespec ts;
    ts.tv_sec = 1;
    ts.tv_nsec = 0;
    if (timerfd_settime(timer_fd, 0, &ts, NULL) == -1) {
        perror("timerfd_settime");
        return EXIT_FAILURE;
    }

    while (1) {
        int nfds = epoll_wait(epoll_fd, &event, MAX_EVENTS, -1);
        if (nfds == -1) {
            perror("epoll_wait");
            return EXIT_FAILURE;
        }

        for (int i = 0; i < nfds; i++) {
            if (event.data.fd == timer_fd) {
                uint64_t missed;
                if (read(timer_fd, &missed, sizeof(missed)) == -1) {
                    perror("read");
                    return EXIT_FAILURE;
                }

                // Do something every second
                printf("Hello, world!\n");
            }
        }
    }

    return EXIT_SUCCESS;
}