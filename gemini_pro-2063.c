//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// Define the port number
#define PORT 8080

// Define the maximum size of the buffer
#define BUFFER_SIZE 1024

// Create a socket
int create_socket() {
    int sockfd;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("Error creating socket");
        exit(1);
    }

    return sockfd;
}

// Bind the socket to the port
int bind_socket(int sockfd, int port) {
    struct sockaddr_in addr;

    // Set the address
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    addr.sin_addr.s_addr = INADDR_ANY;

    // Bind the socket
    if (bind(sockfd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
        perror("Error binding socket");
        exit(1);
    }

    return 0;
}

// Listen for connections
int listen_socket(int sockfd) {
    // Listen for connections
    if (listen(sockfd, 5) == -1) {
        perror("Error listening to socket");
        exit(1);
    }

    return 0;
}

// Accept a connection
int accept_connection(int sockfd) {
    int newsockfd;
    struct sockaddr_in addr;
    socklen_t addrlen;

    // Accept a connection
    newsockfd = accept(sockfd, (struct sockaddr *)&addr, &addrlen);
    if (newsockfd == -1) {
        perror("Error accepting connection");
        exit(1);
    }

    return newsockfd;
}

// Send data to the client
int send_data(int sockfd, char *buffer) {
    int n;

    // Send the data
    n = send(sockfd, buffer, strlen(buffer), 0);
    if (n == -1) {
        perror("Error sending data");
        exit(1);
    }

    return 0;
}

// Receive data from the client
int receive_data(int sockfd, char *buffer) {
    int n;

    // Receive the data
    n = recv(sockfd, buffer, BUFFER_SIZE, 0);
    if (n == -1) {
        perror("Error receiving data");
        exit(1);
    }

    return n;
}

// Close the socket
int close_socket(int sockfd) {
    // Close the socket
    if (close(sockfd) == -1) {
        perror("Error closing socket");
        exit(1);
    }

    return 0;
}

// Main function
int main() {
    int sockfd, newsockfd;
    char buffer[BUFFER_SIZE];

    // Create a socket
    sockfd = create_socket();

    // Bind the socket to the port
    bind_socket(sockfd, PORT);

    // Listen for connections
    listen_socket(sockfd);

    // Accept a connection
    newsockfd = accept_connection(sockfd);

    // Receive data from the client
    receive_data(newsockfd, buffer);

    // Send data to the client
    send_data(newsockfd, buffer);

    // Close the socket
    close_socket(sockfd);

    // Close the new socket
    close_socket(newsockfd);

    return 0;
}