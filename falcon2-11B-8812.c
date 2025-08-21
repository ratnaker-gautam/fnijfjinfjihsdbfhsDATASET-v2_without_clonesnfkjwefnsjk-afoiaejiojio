//Falcon2-11B DATASET v1.0 Category: Checkers Game ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int sockfd, connfd;
    struct sockaddr_in serv_addr, cli_addr;
    int addrlen = sizeof(serv_addr);

    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <hostname>\n", argv[0]);
        exit(1);
    }

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        exit(1);
    }

    memset((char *) &serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind");
        exit(1);
    }

    if (listen(sockfd, 5) < 0) {
        perror("listen");
        exit(1);
    }

    connfd = accept(sockfd, (struct sockaddr *) &cli_addr, (socklen_t *) &addrlen);
    if (connfd < 0) {
        perror("accept");
        exit(1);
    }

    printf("Connected by %s:%d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

    char buffer[BUFFER_SIZE];
    int n;

    while (1) {
        n = read(connfd, buffer, BUFFER_SIZE);
        if (n < 0) {
            perror("read");
            exit(1);
        }

        if (n == 0) {
            printf("Client disconnected\n");
            close(connfd);
            exit(1);
        }

        if (send(connfd, buffer, n, 0) < 0) {
            perror("write");
            exit(1);
        }
    }

    close(connfd);
    close(sockfd);
    return 0;
}