//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define PORT 8080

// Function to handle client connections
void handle_client(int client_socket) {
    char buffer[4096];
    int n;

    // Receive data from the client
    while ((n = recv(client_socket, buffer, sizeof(buffer), 0)) > 0) {
        // Send the data back to the client
        if (send(client_socket, buffer, n, 0) < 0) {
            perror("Error sending data to the client");
        }
    }

    // Close the client socket
    close(client_socket);
}

int main() {
    // Create a socket
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Error creating socket");
        return EXIT_FAILURE;
    }

    // Set the socket options for reuse
    int opt = 1;
    if (setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt)) < 0) {
        perror("Error setting socket options");
        return EXIT_FAILURE;
    }

    // Bind the socket to the port
    struct sockaddr_in server_address;
    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(PORT);
    if (bind(server_socket, (struct sockaddr *) &server_address, sizeof(server_address)) < 0) {
        perror("Error binding socket to port");
        return EXIT_FAILURE;
    }

    // Listen for incoming connections
    if (listen(server_socket, 3) < 0) {
        perror("Error listening for incoming connections");
        return EXIT_FAILURE;
    }

    printf("Server listening on port %d\n", PORT);

    // Accept incoming connections
    while (1) {
        // Accept a client connection
        int client_socket = accept(server_socket, NULL, NULL);
        if (client_socket < 0) {
            perror("Error accepting client connection");
            continue;
        }

        // Handle the client connection
        handle_client(client_socket);
    }

    // Close the server socket
    close(server_socket);

    return EXIT_SUCCESS;
}