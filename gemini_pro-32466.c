//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/types.h>

// Define the port number for the server
#define PORT 8080

// Create a socket
int create_socket() {
    int sockfd;
    struct sockaddr_in servaddr;

    // Create the socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Set the server address
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
    servaddr.sin_port = htons(PORT);

    // Bind the socket to the server address
    if (bind(sockfd, (const struct sockaddr *) &servaddr, sizeof(servaddr)) == -1) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sockfd, 5) == -1) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    return sockfd;
}

// Accept a connection from a client
int accept_connection(int sockfd) {
    int connfd;
    struct sockaddr_in cliaddr;
    socklen_t len;

    // Accept the connection
    len = sizeof(cliaddr);
    connfd = accept(sockfd, (struct sockaddr *) &cliaddr, &len);
    if (connfd == -1) {
        perror("accept");
        exit(EXIT_FAILURE);
    }

    return connfd;
}

// Send data to a client
int send_data(int connfd, char *data) {
    int n;

    // Send the data
    n = write(connfd, data, strlen(data));
    if (n == -1) {
        perror("write");
        exit(EXIT_FAILURE);
    }

    return n;
}

// Receive data from a client
int receive_data(int connfd, char *data) {
    int n;

    // Receive the data
    n = read(connfd, data, 1024);
    if (n == -1) {
        perror("read");
        exit(EXIT_FAILURE);
    }

    return n;
}

// Close a connection
int close_connection(int connfd) {
    // Close the connection
    close(connfd);

    return 0;
}

// Main function
int main() {
    int sockfd, connfd;
    char data[1024];

    // Create a socket
    sockfd = create_socket();

    // Accept a connection from a client
    connfd = accept_connection(sockfd);

    // Send data to the client
    send_data(connfd, "Hello from the server!\n");

    // Receive data from the client
    receive_data(connfd, data);

    // Print the data received from the client
    printf("Data received from the client: %s\n", data);

    // Close the connection
    close_connection(connfd);

    // Close the socket
    close(sockfd);

    return 0;
}