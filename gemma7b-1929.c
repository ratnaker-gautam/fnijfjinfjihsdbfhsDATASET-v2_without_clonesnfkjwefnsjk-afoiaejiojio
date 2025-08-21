//Gemma-7B DATASET v1.0 Category: Port Scanner ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>

#define PORT_RANGE 1024
#define BUFFER_SIZE 1024

int main() {
    int sockfd, port, n, i, flag = 0;
    char buffer[BUFFER_SIZE];
    struct sockaddr_in serv_addr;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(8));
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(1);
    }

    // Bind the socket to a port
    serv_addr.sin_port = htons(PORT_RANGE);
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for connections
    listen(sockfd, 1);

    // Accept a connection
    printf("Waiting for connection...\n");
    struct sockaddr_in client_addr;
    int client_len = sizeof(client_addr);
    sockfd = accept(sockfd, (struct sockaddr *)&client_addr, &client_len);

    // Send a message to the client
    printf("Connection established. Sending message...\n");
    snprintf(buffer, BUFFER_SIZE, "Hello, client!");
    write(sockfd, buffer, strlen(buffer) + 1);

    // Receive a message from the client
    printf("Receiving message...\n");
    n = read(sockfd, buffer, BUFFER_SIZE);
    if (n > 0) {
        printf("Message received: %s\n", buffer);
    }

    // Close the connection
    close(sockfd);

    return 0;
}