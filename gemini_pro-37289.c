//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAXLINE 1024

// Function to handle client connections
void handle_client(int sockfd) {
    char buffer[MAXLINE];
    int n;
    // Receive message from client
    while ((n = recv(sockfd, buffer, MAXLINE, 0)) > 0) {
        // Send message back to client
        send(sockfd, buffer, n, 0);
    }
}

int main() {
    int server_sockfd, new_sockfd, addrlen;
    struct sockaddr_in server_addr, client_addr;

    // Create server socket
    server_sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sockfd < 0) {
        perror("Error creating server socket");
        exit(EXIT_FAILURE);
    }

    // Set server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind server socket to address
    if (bind(server_sockfd, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
        perror("Error binding server socket to address");
        exit(EXIT_FAILURE);
    }

    // Listen for client connections
    if (listen(server_sockfd, 5) < 0) {
        perror("Error listening for client connections");
        exit(EXIT_FAILURE);
    }

    while (1) {
        // Accept client connection
        addrlen = sizeof(client_addr);
        new_sockfd = accept(server_sockfd, (struct sockaddr *) &client_addr, &addrlen);
        if (new_sockfd < 0) {
            perror("Error accepting client connection");
            exit(EXIT_FAILURE);
        }

        // Handle client connection
        handle_client(new_sockfd);

        // Close client connection
        close(new_sockfd);
    }

    // Close server socket
    close(server_sockfd);

    return 0;
}