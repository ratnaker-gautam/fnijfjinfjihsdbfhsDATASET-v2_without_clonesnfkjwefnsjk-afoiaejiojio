//GEMINI-pro DATASET v1.0 Category: Networking ; Style: rigorous
// Simple C program for a TCP server that echoes data back to the client

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>

// Define the port number for the server
#define PORT 8080

int main(int argc, char **argv) {
    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Bind the socket to the port
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        return EXIT_FAILURE;
    }

    // Listen for incoming connections
    if (listen(sockfd, 5) == -1) {
        perror("listen");
        return EXIT_FAILURE;
    }

    // Accept an incoming connection
    struct sockaddr_in client_addr;
    socklen_t client_addr_len = sizeof(client_addr);
    int client_sockfd = accept(sockfd, (struct sockaddr *)&client_addr, &client_addr_len);
    if (client_sockfd == -1) {
        perror("accept");
        return EXIT_FAILURE;
    }

    // Read data from the client
    char buffer[1024];
    ssize_t bytes_read;
    while ((bytes_read = read(client_sockfd, buffer, sizeof(buffer))) > 0) {
        // Echo the data back to the client
        if (write(client_sockfd, buffer, bytes_read) == -1) {
            perror("write");
            return EXIT_FAILURE;
        }
    }

    // Close the client socket
    close(client_sockfd);

    // Close the server socket
    close(sockfd);

    return EXIT_SUCCESS;
}