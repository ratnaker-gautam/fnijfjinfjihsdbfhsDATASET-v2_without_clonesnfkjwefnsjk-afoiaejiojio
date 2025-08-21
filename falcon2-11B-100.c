//Falcon2-11B DATASET v1.0 Category: Building a FTP Client ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 21

int main() {
    int sockfd, bytes;
    struct sockaddr_in server;

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket creation error");
        exit(EXIT_FAILURE);
    }

    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = INADDR_ANY;

    if (bind(sockfd, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("bind error");
        exit(EXIT_FAILURE);
    }

    if (listen(sockfd, 1) < 0) {
        perror("listen error");
        exit(EXIT_FAILURE);
    }

    printf("Waiting for a connection...\n");

    while (1) {
        if ((bytes = accept(sockfd, NULL, NULL)) < 0) {
            perror("accept error");
            exit(EXIT_FAILURE);
        }

        char buffer[1024];
        int n;

        n = read(sockfd, buffer, sizeof(buffer));
        if (n < 0) {
            perror("read error");
            exit(EXIT_FAILURE);
        }

        printf("Received: %s\n", buffer);

        if (strcmp(buffer, "QUIT") == 0) {
            printf("Client disconnected\n");
            close(sockfd);
            break;
        }

        if (send(sockfd, "200 OK\r\n", 9, 0) < 0) {
            perror("send error");
            exit(EXIT_FAILURE);
        }

        if (strcmp(buffer, "USER") == 0) {
            if (send(sockfd, "331 Password required\r\n", 19, 0) < 0) {
                perror("send error");
                exit(EXIT_FAILURE);
            }
        }
    }

    return 0;
}