//Falcon2-11B DATASET v1.0 Category: Socket programming ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

// Define constants
#define MAX_LINE 1024
#define SERVER_PORT 5000

// Function to create a socket
int create_socket() {
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }
    return sockfd;
}

// Function to bind the socket
void bind_socket(int sockfd, struct sockaddr_in *serv_addr) {
    if (bind(sockfd, (struct sockaddr *)serv_addr, sizeof(*serv_addr)) < 0) {
        perror("Binding failed");
        exit(EXIT_FAILURE);
    }
}

// Function to listen for incoming connections
void listen_for_connections(int sockfd, struct sockaddr_in *serv_addr, int backlog) {
    if (listen(sockfd, backlog) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }
}

// Function to accept incoming connections
int accept_connections(int sockfd, struct sockaddr_in *client_addr, socklen_t *addrlen) {
    if ((sockfd = accept(sockfd, client_addr, addrlen)) < 0) {
        perror("Accept failed");
        exit(EXIT_FAILURE);
    }
    return sockfd;
}

// Function to read data from the socket
void read_from_socket(int sockfd, char *buf, int len) {
    if (recv(sockfd, buf, len, 0) < 0) {
        perror("Receive failed");
        exit(EXIT_FAILURE);
    }
}

// Function to write data to the socket
void write_to_socket(int sockfd, char *buf, int len) {
    if (send(sockfd, buf, len, 0) < 0) {
        perror("Send failed");
        exit(EXIT_FAILURE);
    }
}

// Function to close the socket
void close_socket(int sockfd) {
    if (close(sockfd) < 0) {
        perror("Close failed");
        exit(EXIT_FAILURE);
    }
}

// Main function
int main() {
    int sockfd, new_socket;
    struct sockaddr_in serv_addr, client_addr;
    socklen_t addrlen;
    char buf[MAX_LINE];
    int len;

    // Create a socket
    sockfd = create_socket();
    if (sockfd == -1) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Create the server address structure
    memset((char *)&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(SERVER_PORT);

    // Bind the socket to the server address
    bind_socket(sockfd, &serv_addr);

    // Listen for incoming connections
    listen_for_connections(sockfd, &serv_addr, 3);

    // Accept incoming connections
    addrlen = sizeof(client_addr);
    new_socket = accept_connections(sockfd, &client_addr, &addrlen);
    if (new_socket < 0) {
        perror("Accept failed");
        exit(EXIT_FAILURE);
    }

    // Read data from the socket
    read_from_socket(new_socket, buf, MAX_LINE);
    printf("Received data: %s\n", buf);

    // Write data to the socket
    snprintf(buf, MAX_LINE, "Message received.\n");
    write_to_socket(new_socket, buf, strlen(buf));
    close_socket(new_socket);

    return 0;
}