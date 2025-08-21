//GEMINI-pro DATASET v1.0 Category: Firewall ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <signal.h>

// Define the maximum number of connections
#define MAX_CONNECTIONS 10

// Define the port number to listen on
#define PORT 8080

// Define the IP address to listen on
#define IP_ADDRESS "0.0.0.0"

// Create a socket
int create_socket() {
    int sockfd;
    struct sockaddr_in servaddr;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Set the socket options
    int optval = 1;
    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &optval, sizeof(optval)) == -1) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    // Bind the socket to the port
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = inet_addr(IP_ADDRESS);
    servaddr.sin_port = htons(PORT);
    if (bind(sockfd, (struct sockaddr *) &servaddr, sizeof(servaddr)) == -1) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    // Listen for connections
    if (listen(sockfd, MAX_CONNECTIONS) == -1) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    return sockfd;
}

// Accept a connection
int accept_connection(int sockfd) {
    int connfd;
    struct sockaddr_in cliaddr;

    // Accept a connection
    connfd = accept(sockfd, (struct sockaddr *) &cliaddr, (socklen_t *) sizeof(cliaddr));
    if (connfd == -1) {
        perror("accept");
        exit(EXIT_FAILURE);
    }

    return connfd;
}

// Handle a connection
void handle_connection(int connfd) {
    char buffer[1024];
    int n;

    // Read from the client
    n = read(connfd, buffer, sizeof(buffer));
    if (n == -1) {
        perror("read");
        exit(EXIT_FAILURE);
    }

    // Write to the client
    n = write(connfd, buffer, n);
    if (n == -1) {
        perror("write");
        exit(EXIT_FAILURE);
    }

    // Close the connection
    close(connfd);
}

// Main function
int main() {
    int sockfd, connfd;

    // Create a socket
    sockfd = create_socket();

    // Accept connections
    while (1) {
        // Accept a connection
        connfd = accept_connection(sockfd);

        // Handle the connection
        handle_connection(connfd);
    }

    // Close the socket
    close(sockfd);

    return EXIT_SUCCESS;
}