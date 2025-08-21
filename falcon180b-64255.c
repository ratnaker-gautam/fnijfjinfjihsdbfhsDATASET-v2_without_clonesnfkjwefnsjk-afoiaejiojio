//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <errno.h>

#define PORT 12345
#define BACKLOG 5
#define MAXLINE 1024

int main(int argc, char *argv[]) {
    int sockfd, newsockfd, len;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[MAXLINE];

    if (argc < 2) {
        printf("Usage: %s <IP address>\n", argv[0]);
        exit(0);
    }

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("Error creating socket\n");
        exit(0);
    }

    bzero(&serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    inet_pton(AF_INET, argv[1], &serv_addr.sin_addr);
    serv_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("Error binding socket\n");
        exit(0);
    }

    if (listen(sockfd, BACKLOG) < 0) {
        printf("Error listening on socket\n");
        exit(0);
    }

    while (1) {
        printf("Waiting for connection\n");
        len = sizeof(cli_addr);
        newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &len);
        if (newsockfd < 0) {
            printf("Error accepting connection\n");
            exit(0);
        }

        printf("Connection accepted from %s\n", inet_ntoa(cli_addr.sin_addr));

        send(newsockfd, "Welcome to the server!\n", 23, 0);

        while (1) {
            bzero(buffer, MAXLINE);
            memset(buffer, 0, MAXLINE);
            if (recv(newsockfd, buffer, MAXLINE, 0) < 0) {
                printf("Error receiving data\n");
                exit(0);
            }

            if (strcmp(buffer, "quit") == 0) {
                send(newsockfd, "Bye! See you later!\n", 24, 0);
                break;
            }

            printf("Received message: %s\n", buffer);
        }

        close(newsockfd);
    }

    close(sockfd);
    return 0;
}