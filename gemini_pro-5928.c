//GEMINI-pro DATASET v1.0 Category: Networking ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

// A simple C program that acts as a chat server.
// The server listens on a specified port and accepts connections from clients.
// Once a client is connected, the server reads messages from the client and echoes them back to the client.

int main() {
    // Create a socket for the server.
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Set the server's address and port.
    struct sockaddr_in server_address;
    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(5000);

    // Bind the socket to the server's address and port.
    if (bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) == -1) {
        perror("bind");
        return EXIT_FAILURE;
    }

    // Listen for connections from clients.
    if (listen(server_socket, 5) == -1) {
        perror("listen");
        return EXIT_FAILURE;
    }

    // Accept connections from clients.
    int client_socket;
    while ((client_socket = accept(server_socket, NULL, NULL)) != -1) {
        // Read messages from the client.
        char buffer[1024];
        memset(buffer, 0, sizeof(buffer));
        int bytes_received = recv(client_socket, buffer, sizeof(buffer), 0);
        if (bytes_received == -1) {
            perror("recv");
            continue;
        }

        // Echo the messages back to the client.
        if (send(client_socket, buffer, bytes_received, 0) == -1) {
            perror("send");
            continue;
        }

        // Close the connection with the client.
        close(client_socket);
    }

    // Close the server socket.
    close(server_socket);

    return EXIT_SUCCESS;
}