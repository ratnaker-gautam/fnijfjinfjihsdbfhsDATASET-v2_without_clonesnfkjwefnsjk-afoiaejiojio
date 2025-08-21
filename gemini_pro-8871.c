//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: accurate
/*
 * Example of a simple TCP echo server using C sockets.
 * This server listens on a specified port and echoes back any data received from a client.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 6000
#define BUFFER_SIZE 1024

int main() {
    int server_fd, client_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_len;
    char buffer[BUFFER_SIZE];

    // Create the server socket.
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Set the server address and port.
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket to the server address.
    if (bind(server_fd, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections.
    if (listen(server_fd, 5) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    // Accept an incoming connection.
    client_addr_len = sizeof(client_addr);
    if ((client_fd = accept(server_fd, (struct sockaddr *) &client_addr, &client_addr_len)) < 0) {
        perror("accept");
        exit(EXIT_FAILURE);
    }

    // Echo back any data received from the client.
    while (1) {
        int bytes_received;
        if ((bytes_received = recv(client_fd, buffer, BUFFER_SIZE, 0)) <= 0) {
            perror("recv");
            break;
        }

        if (send(client_fd, buffer, bytes_received, 0) < 0) {
            perror("send");
            break;
        }
    }

    // Close the client socket.
    close(client_fd);

    // Close the server socket.
    close(server_fd);

    return EXIT_SUCCESS;
}