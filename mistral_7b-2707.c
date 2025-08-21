//MISTRAL-7B DATASET v1.0 Category: Networking ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define SERVER_PORT 8080
#define BUFFER_SIZE 1024

int main() {
    int sockfd;
    struct sockaddr_in serv_addr;
    char buffer[BUFFER_SIZE];

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket creation error");
        exit(EXIT_FAILURE);
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(SERVER_PORT);

    if (inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr) <= 0) {
        perror("invalid address / address not supported");
        exit(EXIT_FAILURE);
    }

    if (connect(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("connection failed");
        exit(EXIT_FAILURE);
    }

    printf("Connected to server\n");

    while (1) {
        fputs("Enter message: ", stdout);
        fgets(buffer, BUFFER_SIZE, stdin);

        if (strncmp(buffer, "exit\n", 5) == 0) {
            send(sockfd, buffer, strlen(buffer), 0);
            close(sockfd);
            exit(EXIT_SUCCESS);
        }

        send(sockfd, buffer, strlen(buffer), 0);
        memset(buffer, 0, BUFFER_SIZE);

        ssize_t recv_size = recv(sockfd, buffer, BUFFER_SIZE, 0);
        if (recv_size <= 0) {
            perror("error reading from socket");
            exit(EXIT_FAILURE);
        }

        printf("Received: %s\n", buffer);
    }

    return 0;
}