//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <unistd.h>

// Define the port number
#define PORT 8080

// Define the maximum buffer size
#define BUFFER_SIZE 1024

// Create a socket
int create_socket() {
    int sockfd;
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }
    return sockfd;
}

// Bind the socket to a port
void bind_socket(int sockfd, int port) {
    struct sockaddr_in servaddr;
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
    servaddr.sin_port = htons(port);
    if (bind(sockfd, (struct sockaddr *) &servaddr, sizeof(servaddr)) < 0) {
        perror("bind");
        exit(EXIT_FAILURE);
    }
}

// Listen for incoming connections
void listen_for_connections(int sockfd) {
    if (listen(sockfd, 5) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }
}

// Accept an incoming connection
int accept_connection(int sockfd) {
    int newsockfd;
    struct sockaddr_in cliaddr;
    socklen_t clilen;
    clilen = sizeof(cliaddr);
    newsockfd = accept(sockfd, (struct sockaddr *) &cliaddr, &clilen);
    if (newsockfd < 0) {
        perror("accept");
        exit(EXIT_FAILURE);
    }
    return newsockfd;
}

// Read data from a socket
int read_from_socket(int sockfd, char *buffer, int buffer_size) {
    int n;
    n = read(sockfd, buffer, buffer_size);
    if (n < 0) {
        perror("read");
        exit(EXIT_FAILURE);
    }
    return n;
}

// Write data to a socket
int write_to_socket(int sockfd, char *buffer, int buffer_size) {
    int n;
    n = write(sockfd, buffer, buffer_size);
    if (n < 0) {
        perror("write");
        exit(EXIT_FAILURE);
    }
    return n;
}

// Close a socket
void close_socket(int sockfd) {
    close(sockfd);
}

// Main function
int main() {
    int sockfd, newsockfd, n;
    char buffer[BUFFER_SIZE];

    // Create a socket
    sockfd = create_socket();

    // Bind the socket to a port
    bind_socket(sockfd, PORT);

    // Listen for incoming connections
    listen_for_connections(sockfd);

    // Accept an incoming connection
    newsockfd = accept_connection(sockfd);

    // Read data from the socket
    n = read_from_socket(newsockfd, buffer, BUFFER_SIZE);

    // Write data to the socket
    write_to_socket(newsockfd, buffer, n);

    // Close the sockets
    close_socket(sockfd);
    close_socket(newsockfd);

    return 0;
}