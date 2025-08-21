//GPT-4o-mini DATASET v1.0 Category: Networking ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_BUFFER 1024
#define BACKLOG 10

void handle_client(int new_socket) {
    char buffer[MAX_BUFFER];
    int bytes_read;

    // Welcome message
    const char *welcome_msg = "Welcome to the simple echo server!\n";
    send(new_socket, welcome_msg, strlen(welcome_msg), 0);

    while ((bytes_read = read(new_socket, buffer, sizeof(buffer) - 1)) > 0) {
        buffer[bytes_read] = '\0'; // Null-terminate the received string
        printf("Received: %s", buffer);
        send(new_socket, buffer, bytes_read, 0); // Echo back
    }

    printf("Client disconnected.\n");
    close(new_socket);
}

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);

    // Create socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set the options for the socket
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT,
                   &opt, sizeof(opt))) {
        perror("Set socket options failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    // Prepare the sockaddr_in structure
    address.sin_family = AF_INET; // IPv4
    address.sin_addr.s_addr = INADDR_ANY; // Any IP address
    address.sin_port = htons(PORT); // Port number

    // Bind the socket
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Binding failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    // Start listening for incoming connections
    if (listen(server_fd, BACKLOG) < 0) {
        perror("Listening failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    printf("Server is up and running on port %d\n", PORT);

    while (1) {
        // Accept incoming connections
        printf("Waiting for connections...\n");
        new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen);
        if (new_socket < 0) {
            perror("Connection acceptance failed");
            continue; // Continue to accept other connections
        }

        printf("Connected to client\n");
        handle_client(new_socket); // Handle client in a function
    }

    // Close the server socket
    close(server_fd);
    return 0;
}