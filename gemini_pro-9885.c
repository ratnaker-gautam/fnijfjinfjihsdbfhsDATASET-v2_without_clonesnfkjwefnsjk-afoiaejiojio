//GEMINI-pro DATASET v1.0 Category: System event logger ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/epoll.h>

#define PORT 8080
#define MAX_EVENTS 10

struct event {
    int fd;
    char *buf;
    size_t len;
};

struct event_loop {
    int epoll_fd;
    struct event events[MAX_EVENTS];
    int num_events;
};

void event_loop_init(struct event_loop *loop) {
    loop->epoll_fd = epoll_create1(0);
    if (loop->epoll_fd == -1) {
        perror("epoll_create1");
        exit(1);
    }
    loop->num_events = 0;
}

void event_loop_destroy(struct event_loop *loop) {
    close(loop->epoll_fd);
    for (int i = 0; i < loop->num_events; i++) {
        free(loop->events[i].buf);
    }
}

void event_loop_add(struct event_loop *loop, int fd, char *buf, size_t len) {
    struct epoll_event ev;
    ev.events = EPOLLIN;
    ev.data.fd = fd;
    if (epoll_ctl(loop->epoll_fd, EPOLL_CTL_ADD, fd, &ev) == -1) {
        perror("epoll_ctl");
        exit(1);
    }
    loop->events[loop->num_events].fd = fd;
    loop->events[loop->num_events].buf = buf;
    loop->events[loop->num_events].len = len;
    loop->num_events++;
}

void event_loop_remove(struct event_loop *loop, int fd) {
    for (int i = 0; i < loop->num_events; i++) {
        if (loop->events[i].fd == fd) {
            epoll_ctl(loop->epoll_fd, EPOLL_CTL_DEL, fd, NULL);
            free(loop->events[i].buf);
            loop->num_events--;
            for (int j = i; j < loop->num_events; j++) {
                loop->events[j] = loop->events[j + 1];
            }
            break;
        }
    }
}

void event_loop_run(struct event_loop *loop) {
    while (1) {
        struct epoll_event events[MAX_EVENTS];
        int num_events = epoll_wait(loop->epoll_fd, events, MAX_EVENTS, -1);
        if (num_events == -1) {
            perror("epoll_wait");
            exit(1);
        }
        for (int i = 0; i < num_events; i++) {
            int fd = events[i].data.fd;
            char buf[1024];
            ssize_t len = read(fd, buf, sizeof(buf));
            if (len == -1) {
                perror("read");
                exit(1);
            } else if (len == 0) {
                event_loop_remove(loop, fd);
            } else {
                printf("%s\n", buf);
            }
        }
    }
}

int main(int argc, char *argv[]) {
    struct event_loop loop;
    event_loop_init(&loop);

    int listen_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_fd == -1) {
        perror("socket");
        exit(1);
    }

    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_ANY);
    addr.sin_port = htons(PORT);

    if (bind(listen_fd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
        perror("bind");
        exit(1);
    }

    if (listen(listen_fd, 10) == -1) {
        perror("listen");
        exit(1);
    }

    event_loop_add(&loop, listen_fd, NULL, 0);

    event_loop_run(&loop);

    event_loop_destroy(&loop);

    return 0;
}