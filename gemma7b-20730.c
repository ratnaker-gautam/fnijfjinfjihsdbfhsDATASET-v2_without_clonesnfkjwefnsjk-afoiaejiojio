//Gemma-7B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>

#define MAX_BUFFER_SIZE 1024

int main() {
    // Define the network socket and endpoint
    int sockfd, port = 8080;
    struct sockaddr_in sock_addr;

    // Create the socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(port));
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(1);
    }

    // Bind the socket to the endpoint
    sock_addr.sin_family = AF_INET;
    sock_addr.sin_port = htons(port);
    if (bind(sockfd, (struct sockaddr *)&sock_addr, sizeof(sock_addr)) < 0) {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for connections
    printf("Listening for connections...\n");
    while (1) {
        // Accept a connection
        int clientfd = accept(sockfd, NULL, NULL);
        if (clientfd < 0) {
            perror("Error accepting connection");
            continue;
        }

        // Receive data
        char buffer[MAX_BUFFER_SIZE];
        int bytes_received = recv(clientfd, buffer, MAX_BUFFER_SIZE, 0);
        if (bytes_received < 0) {
            perror("Error receiving data");
            continue;
        }

        // Print the received data
        printf("Received %d bytes of data: %s\n", bytes_received, buffer);

        // Send a response
        char response[] = "Hello, client!";
        int bytes_sent = send(clientfd, response, strlen(response), 0);
        if (bytes_sent < 0) {
            perror("Error sending data");
            continue;
        }

        // Close the connection
        close(clientfd);
    }

    return 0;
}