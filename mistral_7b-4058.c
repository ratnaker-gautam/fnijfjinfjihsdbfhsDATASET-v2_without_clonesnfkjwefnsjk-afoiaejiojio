//MISTRAL-7B DATASET v1.0 Category: TCP/IP Programming ; Style: interoperable
#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define SERVER_PORT 8080
#define BUFFER_SIZE 1024

int main() {
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);

    // Replace with the server IP address
    inet_pton(AF_INET, "192.168.1.100", &server_addr.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connection failed");
        close(sockfd);
        exit(EXIT_FAILURE);
    }

    const char *message = "Hello, Server!";
    if (send(sockfd, message, strlen(message), 0) < 0) {
        perror("sending message failed");
        close(sockfd);
        exit(EXIT_FAILURE);
    }

    char response[BUFFER_SIZE];
    ssize_t bytes_received = recv(sockfd, response, BUFFER_SIZE, 0);
    if (bytes_received <= 0) {
        perror("receiving message failed");
        close(sockfd);
        exit(EXIT_FAILURE);
    }

    printf("Server replied: %s\n", response);

    close(sockfd);
    return EXIT_SUCCESS;
}