//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define BUFFER_SIZE 1024

int main() {
    // Create a socket.
    int socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_fd == -1) {
        perror("socket()");
        exit(EXIT_FAILURE);
    }

    // Set up the server address.
    struct sockaddr_in server_address;
    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(54321);
    if (inet_pton(AF_INET, "127.0.0.1", &server_address.sin_addr) <= 0) {
        perror("inet_pton()");
        exit(EXIT_FAILURE);
    }

    // Connect to the server.
    if (connect(socket_fd, (struct sockaddr *) &server_address, sizeof(server_address)) == -1) {
        perror("connect()");
        exit(EXIT_FAILURE);
    }

    // Send a message to the server.
    char *message = "Hello, my dearest server!";
    if (send(socket_fd, message, strlen(message), 0) == -1) {
        perror("send()");
        exit(EXIT_FAILURE);
    }

    // Receive a message from the server.
    char buffer[BUFFER_SIZE];
    memset(buffer, 0, sizeof(buffer));
    if (recv(socket_fd, buffer, BUFFER_SIZE, 0) == -1) {
        perror("recv()");
        exit(EXIT_FAILURE);
    }

    // Print the message from the server.
    printf("The server says: %s\n", buffer);

    // Close the socket.
    close(socket_fd);

    return 0;
}