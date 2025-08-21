//Code Llama-13B DATASET v1.0 Category: Client Server Application ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_CLIENTS 5

int main(int argc, char *argv[]) {
    int sockfd, new_sockfd;
    struct sockaddr_in server, client;
    socklen_t client_len = sizeof(client);
    char buffer[1024];

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error opening socket");
        exit(1);
    }

    // Initialize socket address structs
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);
    bzero(&(server.sin_zero), 8);

    // Bind socket to port
    if (bind(sockfd, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sockfd, MAX_CLIENTS) < 0) {
        perror("Error listening for incoming connections");
        exit(1);
    }

    printf("Server listening on port %d\n", PORT);

    while (1) {
        // Accept incoming connection
        new_sockfd = accept(sockfd, (struct sockaddr *)&client, &client_len);
        if (new_sockfd < 0) {
            perror("Error accepting incoming connection");
            exit(1);
        }

        printf("New client connected: %s:%d\n", inet_ntoa(client.sin_addr), ntohs(client.sin_port));

        // Receive data from client
        memset(buffer, 0, 1024);
        if (read(new_sockfd, buffer, 1024) < 0) {
            perror("Error reading from client");
            exit(1);
        }

        // Print received data
        printf("Received data: %s\n", buffer);

        // Send response to client
        if (write(new_sockfd, "Hello, client!", 14) < 0) {
            perror("Error writing to client");
            exit(1);
        }

        // Close connection
        close(new_sockfd);
    }

    return 0;
}