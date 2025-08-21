//GPT-4o-mini DATASET v1.0 Category: Networking ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    int bytes_read;

    // Send welcome message
    const char *welcome_msg = "Welcome to the Echo Server! Type 'exit' to disconnect.\n";
    send(client_socket, welcome_msg, strlen(welcome_msg), 0);

    // Server loop to handle client requests
    while (1) {
        memset(buffer, 0, BUFFER_SIZE);
        bytes_read = recv(client_socket, buffer, BUFFER_SIZE - 1, 0);
        
        if (bytes_read <= 0) {
            break; // Client has disconnected
        }

        buffer[bytes_read] = '\0'; // Null-terminate the buffer
        printf("Client: %s", buffer);

        // Check for exit command
        if (strncmp(buffer, "exit", 4) == 0) {
            send(client_socket, "Goodbye!\n", strlen("Goodbye!\n"), 0);
            break;
        }

        // Echo the message back to the client
        send(client_socket, buffer, bytes_read, 0);
    }

    close(client_socket);
    printf("Client disconnected.\n");
}

int main() {
    int server_fd, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);

    // Create socket
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        error("Socket creation failed");
    }

    // Set socket options to reuse address
    int opt = 1;
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
        error("Set socket options failed");
    }

    // Bind socket to the specified port
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY; // Bind to all interfaces
    server_addr.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error("Bind failed");
    }

    // Listen for incoming connections
    if (listen(server_fd, 5) < 0) {
        error("Listen failed");
    }

    printf("Server is listening on port %d...\n", PORT);

    // Main loop to accept clients
    while (1) {
        if ((client_socket = accept(server_fd, (struct sockaddr *)&client_addr, &addr_len)) < 0) {
            error("Accept failed");
        }

        printf("Client connected.\n");
        handle_client(client_socket);
    }

    // Close the server socket (never reached in this example)
    close(server_fd);
    return 0;
}