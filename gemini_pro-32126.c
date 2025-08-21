//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/epoll.h>
#include <fcntl.h>
#include <errno.h>

#define MAX_EVENTS 1024

int main() {
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        return EXIT_FAILURE;
    }

    struct sockaddr_in servaddr;
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
    servaddr.sin_port = htons(8080);

    if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
        perror("bind");
        return EXIT_FAILURE;
    }

    if (listen(sockfd, 5) == -1) {
        perror("listen");
        return EXIT_FAILURE;
    }

    int epollfd = epoll_create1(0);
    if (epollfd == -1) {
        perror("epoll_create1");
        return EXIT_FAILURE;
    }

    struct epoll_event ev;
    ev.events = EPOLLIN;
    ev.data.fd = sockfd;

    if (epoll_ctl(epollfd, EPOLL_CTL_ADD, sockfd, &ev) == -1) {
        perror("epoll_ctl");
        return EXIT_FAILURE;
    }

    struct epoll_event events[MAX_EVENTS];

    while (1) {
        int nfds = epoll_wait(epollfd, events, MAX_EVENTS, -1);
        if (nfds == -1) {
            perror("epoll_wait");
            return EXIT_FAILURE;
        }

        for (int i = 0; i < nfds; i++) {
            if (events[i].data.fd == sockfd) {
                int connfd = accept(sockfd, NULL, NULL);
                if (connfd == -1) {
                    perror("accept");
                    return EXIT_FAILURE;
                }

                ev.events = EPOLLIN;
                ev.data.fd = connfd;

                if (epoll_ctl(epollfd, EPOLL_CTL_ADD, connfd, &ev) == -1) {
                    perror("epoll_ctl");
                    return EXIT_FAILURE;
                }

                printf("New connection accepted: %d\n", connfd);

            } else {
                int connfd = events[i].data.fd;

                char buffer[1024];
                int nread = read(connfd, buffer, sizeof(buffer));
                if (nread == -1) {
                    perror("read");
                    return EXIT_FAILURE;
                } else if (nread == 0) {
                    printf("Connection closed: %d\n", connfd);

                    if (epoll_ctl(epollfd, EPOLL_CTL_DEL, connfd, NULL) == -1) {
                        perror("epoll_ctl");
                        return EXIT_FAILURE;
                    }

                    close(connfd);

                } else {
                    buffer[nread] = '\0';
                    printf("Received message from %d: %s\n", connfd, buffer);

                    int nwrite = write(connfd, "Hello from server!\n", strlen("Hello from server!\n"));
                    if (nwrite == -1) {
                        perror("write");
                        return EXIT_FAILURE;
                    }
                }
            }
        }
    }

    return EXIT_SUCCESS;
}