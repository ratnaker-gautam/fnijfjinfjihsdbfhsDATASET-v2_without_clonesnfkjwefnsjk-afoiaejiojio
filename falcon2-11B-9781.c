//Falcon2-11B DATASET v1.0 Category: Physics simulation ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

void chat_server(int port) {
    int listenfd, connfd;
    struct sockaddr_in servaddr;
    int opt = 1;

    listenfd = socket(AF_INET, SOCK_STREAM, 0);
    if (listenfd < 0) {
        perror("socket");
        exit(1);
    }

    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = INADDR_ANY;
    servaddr.sin_port = htons(port);

    if (bind(listenfd, (struct sockaddr*)&servaddr, sizeof(servaddr)) < 0) {
        perror("bind");
        exit(1);
    }

    if (listen(listenfd, 5) < 0) {
        perror("listen");
        exit(1);
    }

    for (;;) {
        connfd = accept(listenfd, NULL, NULL);
        if (connfd < 0) {
            perror("accept");
            continue;
        }

        char buffer[256];
        int nread = 0;

        while (1) {
            nread = read(connfd, buffer, sizeof(buffer) - 1);
            if (nread < 0) {
                perror("read");
                close(connfd);
                break;
            } else if (nread == 0) {
                close(connfd);
                break;
            } else if (nread == 1) {
                write(connfd, "I'm sorry Dave, I'm afraid I can't do that.\n", 35);
                close(connfd);
                break;
            } else {
                buffer[nread] = 0;
                printf("Received message: %s\n", buffer);
            }
        }
    }
}

void chat_client(const char* ip, int port) {
    int connfd;
    struct sockaddr_in cliaddr;
    int opt = 1;

    connfd = socket(AF_INET, SOCK_STREAM, 0);
    if (connfd < 0) {
        perror("socket");
        exit(1);
    }

    memset(&cliaddr, 0, sizeof(cliaddr));
    cliaddr.sin_family = AF_INET;
    cliaddr.sin_port = htons(port);
    if (inet_pton(AF_INET, ip, &cliaddr.sin_addr) <= 0) {
        perror("inet_pton");
        exit(1);
    }

    if (connect(connfd, (struct sockaddr*)&cliaddr, sizeof(cliaddr)) < 0) {
        perror("connect");
        exit(1);
    }

    char buffer[256];
    int nread = 0;

    while (1) {
        nread = read(connfd, buffer, sizeof(buffer) - 1);
        if (nread < 0) {
            perror("read");
            close(connfd);
            break;
        } else if (nread == 0) {
            close(connfd);
            break;
        } else if (nread == 1) {
            write(connfd, "I'm sorry Dave, I'm afraid I can't do that.\n", 35);
            close(connfd);
            break;
        } else {
            buffer[nread] = 0;
            printf("Received message: %s\n", buffer);
            write(connfd, "Hello from client\n", 18);
        }
    }
}

void chat_message(int sockfd, const char* message, const char* ip, int port) {
    char buffer[256];

    if (write(sockfd, message, strlen(message)) < 0) {
        perror("write");
        exit(1);
    }

    if (inet_pton(AF_INET, ip, &buffer) <= 0) {
        perror("inet_pton");
        exit(1);
    }

    if (connect(sockfd, (struct sockaddr*)&buffer, sizeof(buffer)) < 0) {
        perror("connect");
        exit(1);
    }

    char response[256];
    if (read(sockfd, response, sizeof(response)) < 0) {
        perror("read");
        exit(1);
    }

    printf("Response: %s\n", response);
}

int main() {
    chat_server(8080);
    chat_client("127.0.0.1", 8080);
    chat_message(1, "Hello from client", "127.0.0.1", 8080);

    return 0;
}