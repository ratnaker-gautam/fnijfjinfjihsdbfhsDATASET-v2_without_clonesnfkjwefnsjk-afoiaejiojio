//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CLIENT_CONNECTIONS 1024
#define PORT_RANGE 1024

int main(int argc, char *argv[]) {
    int sockfd, client_sockfd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    char buffer[2048];
    int port;

    // Initialize socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set address and port number
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT_RANGE);

    // Bind socket to address and port
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Binding failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sockfd, MAX_CLIENT_CONNECTIONS) < 0) {
        perror("Listening failed");
        exit(EXIT_FAILURE);
    }

    printf("Listening on port %d...\n", server_addr.sin_port);

    while (1) {
        // Accept incoming connection
        client_sockfd = accept(sockfd, (struct sockaddr *)&client_addr, &client_len);
        if (client_sockfd < 0) {
            perror("Accept failed");
            exit(EXIT_FAILURE);
        }

        // Read data from client
        read(client_sockfd, buffer, 2048);

        // Check if client sent a valid port number
        if (sscanf(buffer, "%d", &port) < 1) {
            printf("Invalid port number received from client\n");
            close(client_sockfd);
            continue;
        }

        // Connect to the client's specified port
        if (connect(client_sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
            perror("Connect failed");
            close(client_sockfd);
            continue;
        }

        // Send a response back to the client
        send(client_sockfd, "Hello, client!", 13, 0);

        // Close the socket
        close(client_sockfd);
    }

    return 0;
}