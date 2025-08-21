//GEMINI-pro DATASET v1.0 Category: Networking ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <arpa/inet.h>

int main() {
    // Create a socket.
    int socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_fd == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Bind the socket to an address.
    struct sockaddr_in address;
    address.sin_family = AF_INET;
    address.sin_port = htons(8080);
    address.sin_addr.s_addr = INADDR_ANY;
    if (bind(socket_fd, (struct sockaddr *)&address, sizeof(address)) == -1) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    // Listen for connections.
    if (listen(socket_fd, 5) == -1) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    // Accept a connection.
    int client_socket_fd = accept(socket_fd, NULL, NULL);
    if (client_socket_fd == -1) {
        perror("accept");
        exit(EXIT_FAILURE);
    }

    // Read data from the client.
    char buffer[1024];
    ssize_t bytes_read = recv(client_socket_fd, buffer, sizeof(buffer), 0);
    if (bytes_read == -1) {
        perror("recv");
        exit(EXIT_FAILURE);
    }

    // Write data to the client.
    const char *message = "Hello, world!\n";
    ssize_t bytes_written = send(client_socket_fd, message, strlen(message), 0);
    if (bytes_written == -1) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    // Close the client socket.
    if (close(client_socket_fd) == -1) {
        perror("close");
        exit(EXIT_FAILURE);
    }

    // Close the socket.
    if (close(socket_fd) == -1) {
        perror("close");
        exit(EXIT_FAILURE);
    }

    return EXIT_SUCCESS;
}