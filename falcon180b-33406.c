//Falcon-180B DATASET v1.0 Category: Networking ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>

#define BUFFER_SIZE 1024

int main() {
    int sockfd, newsockfd, portno, clilen, client_socket;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[BUFFER_SIZE];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("Error creating socket\n");
        exit(0);
    }

    bzero(&serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(8080);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("Error binding socket\n");
        exit(0);
    }

    listen(sockfd, 5);

    clilen = sizeof(cli_addr);
    puts("Waiting for client connection...");

    client_socket = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);
    if (client_socket < 0) {
        printf("Error accepting connection\n");
        exit(0);
    }

    puts("Client connected successfully");

    while (1) {
        bzero(buffer, BUFFER_SIZE);
        read(client_socket, buffer, BUFFER_SIZE);
        printf("Received message: %s", buffer);

        send(client_socket, buffer, strlen(buffer), 0);
    }

    close(sockfd);
    close(client_socket);

    return 0;
}