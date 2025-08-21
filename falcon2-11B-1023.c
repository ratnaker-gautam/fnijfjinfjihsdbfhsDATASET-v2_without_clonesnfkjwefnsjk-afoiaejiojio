//Falcon2-11B DATASET v1.0 Category: Simple Web Server ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(EXIT_FAILURE);
    }

    // Create a server address structure
    struct sockaddr_in server_address;
    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(8080);

    // Bind the socket to the address structure
    if (bind(sockfd, (struct sockaddr*)&server_address, sizeof(server_address)) < 0) {
        perror("Error binding to socket");
        exit(EXIT_FAILURE);
    }

    // Start listening for incoming connections
    if (listen(sockfd, 5) < 0) {
        perror("Error listening on socket");
        exit(EXIT_FAILURE);
    }

    printf("Simple Web Server is listening on port 8080\n");

    while (1) {
        // Accept a new connection
        int client_fd = accept(sockfd, NULL, NULL);
        if (client_fd < 0) {
            perror("Error accepting client connection");
            exit(EXIT_FAILURE);
        }

        // Get the client's address information
        struct sockaddr_in client_address;
        socklen_t client_len = sizeof(client_address);
        if (getsockname(client_fd, (struct sockaddr*)&client_address, &client_len) < 0) {
            perror("Error getting client address");
            exit(EXIT_FAILURE);
        }

        printf("Client connected from %s:%d\n", inet_ntoa(client_address.sin_addr), ntohs(client_address.sin_port));

        // Read data from the client
        char buffer[1024];
        int bytes_read = recv(client_fd, buffer, sizeof(buffer), 0);
        if (bytes_read < 0) {
            perror("Error reading from client");
            exit(EXIT_FAILURE);
        }

        // Send data back to the client
        printf("Sending %s back to the client\n", buffer);
        if (send(client_fd, buffer, bytes_read, 0) < 0) {
            perror("Error writing to client");
            exit(EXIT_FAILURE);
        }

        // Close the client connection
        close(client_fd);
    }

    return 0;
}