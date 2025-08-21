//GEMINI-pro DATASET v1.0 Category: Simple HTTP Proxy ; Style: safe
#include <arpa/inet.h>
#include <netinet/in.h>
#include <signal.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>

static bool running = true;

static void handle_signal(int sig) {
    running = false;
}

static int create_socket(struct sockaddr_in *addr) {
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        return -1;
    }
    if (bind(sockfd, (struct sockaddr *)addr, sizeof(*addr)) < 0) {
        perror("bind");
        close(sockfd);
        return -1;
    }
    if (listen(sockfd, 5) < 0) {
        perror("listen");
        close(sockfd);
        return -1;
    }
    return sockfd;
}

static int handle_client(int clientfd) {
    char buf[4096];
    ssize_t nread;
    while ((nread = read(clientfd, buf, sizeof(buf))) > 0) {
        write(clientfd, buf, nread);
    }
    if (nread < 0) {
        perror("read");
        return -1;
    }
    return 0;
}

int main(void) {
    struct sockaddr_in addr;
    int serverfd, clientfd;
    socklen_t addrlen;

    signal(SIGINT, handle_signal);

    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = INADDR_ANY;

    serverfd = create_socket(&addr);
    if (serverfd < 0) {
        return EXIT_FAILURE;
    }

    while (running) {
        addrlen = sizeof(addr);
        clientfd = accept(serverfd, (struct sockaddr *)&addr, &addrlen);
        if (clientfd < 0) {
            perror("accept");
            continue;
        }
        if (handle_client(clientfd) < 0) {
            close(clientfd);
            continue;
        }
        close(clientfd);
    }

    close(serverfd);
    return EXIT_SUCCESS;
}