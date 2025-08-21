//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: active
/*
 * Socket Programming Example: Echo Server
 *
 * This program creates a socket and listens for incoming connections.
 * When a connection is established, the program echoes back any
 * data that is received from the client.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int main() {
    // Create a socket.
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Bind the socket to an address.
    struct sockaddr_in server_address;
    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(PORT);
    server_address.sin_addr.s_addr = INADDR_ANY;
    if (bind(server_socket, (struct sockaddr *) &server_address, sizeof(server_address)) == -1) {
        perror("bind");
        return EXIT_FAILURE;
    }

    // Listen for incoming connections.
    if (listen(server_socket, 5) == -1) {
        perror("listen");
        return EXIT_FAILURE;
    }

    // Accept incoming connections.
    int client_socket;
    while ((client_socket = accept(server_socket, NULL, NULL)) != -1) {
        // Receive data from the client.
        char buffer[BUFFER_SIZE];
        int bytes_received = recv(client_socket, buffer, BUFFER_SIZE, 0);
        if (bytes_received == -1) {
            perror("recv");
            return EXIT_FAILURE;
        }

        // Echo the data back to the client.
        if (send(client_socket, buffer, bytes_received, 0) == -1) {
            perror("send");
            return EXIT_FAILURE;
        }

        // Close the client socket.
        close(client_socket);
    }

    // Close the server socket.
    close(server_socket);

    return EXIT_SUCCESS;
}