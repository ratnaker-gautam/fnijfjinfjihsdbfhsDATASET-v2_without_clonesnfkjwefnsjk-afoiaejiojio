//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 1024

int main() {
    int sockfd, newsockfd;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[BUFFER_SIZE];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("Error creating socket\n");
        exit(1);
    }

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(8080);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("Error binding socket\n");
        exit(1);
    }

    if (listen(sockfd, 5) < 0) {
        printf("Error listening on socket\n");
        exit(1);
    }

    printf("Waiting for client to connect...\n");

    newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, sizeof(cli_addr));
    if (newsockfd < 0) {
        printf("Error accepting connection\n");
        exit(1);
    }

    printf("Connection established with client at IP address %s and port %d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

    while (1) {
        memset(buffer, 0, BUFFER_SIZE);
        if (recv(newsockfd, buffer, BUFFER_SIZE, 0) < 0) {
            printf("Error receiving data from client\n");
            exit(1);
        }

        printf("Received message from client: %s\n", buffer);

        if (send(newsockfd, buffer, strlen(buffer), 0) < 0) {
            printf("Error sending data to client\n");
            exit(1);
        }
    }

    close(newsockfd);
    close(sockfd);

    return 0;
}