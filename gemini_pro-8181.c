//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

// Define the port number for the server
#define PORT 8080

// Main function
int main() {
    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("Failed to create socket");
        exit(1);
    }

    // Create a server address structure
    struct sockaddr_in servaddr;
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
    servaddr.sin_port = htons(PORT);

    // Bind the socket to the server address
    if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
        perror("Failed to bind socket");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sockfd, 5) == -1) {
        perror("Failed to listen for connections");
        exit(1);
    }

    // Accept an incoming connection
    int connfd = accept(sockfd, (struct sockaddr *)NULL, NULL);
    if (connfd == -1) {
        perror("Failed to accept connection");
        exit(1);
    }

    // Read data from the client
    char buffer[1024];
    int n;
    while ((n = read(connfd, buffer, sizeof(buffer))) > 0) {
        // Write the data back to the client
        if (write(connfd, buffer, n) == -1) {
            perror("Failed to write to client");
            exit(1);
        }
    }

    // Close the connections
    close(sockfd);
    close(connfd);

    return 0;
}