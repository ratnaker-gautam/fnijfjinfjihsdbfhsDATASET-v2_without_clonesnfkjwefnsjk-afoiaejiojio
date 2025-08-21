//Falcon2-11B DATASET v1.0 Category: Simple HTTP Proxy ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

#define PORT 8080

int main() {
    int sockfd, connfd, n;
    struct sockaddr_in server, cli;
    char buffer[1024];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(sockfd, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("connect");
        exit(EXIT_FAILURE);
    }

    while (1) {
        bzero(buffer, sizeof(buffer));
        n = read(sockfd, buffer, sizeof(buffer));
        printf("%s", buffer);
        if (n < 0) {
            perror("read");
            exit(EXIT_FAILURE);
        }
        if (strcmp(buffer, "quit\n") == 0) {
            break;
        }
        bzero(buffer, sizeof(buffer));
        sprintf(buffer, "HTTP/1.1 200 OK\r\nContent-Length: %d\r\n\r\n", n);
        n = write(sockfd, buffer, strlen(buffer));
        if (n < 0) {
            perror("write");
            exit(EXIT_FAILURE);
        }
        connfd = accept(sockfd, (struct sockaddr *)&cli, &n);
        if (connfd < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }
        dup2(connfd, 0);
        dup2(connfd, 1);
        dup2(connfd, 2);
        close(sockfd);
        close(connfd);
    }
    close(sockfd);
    return 0;
}