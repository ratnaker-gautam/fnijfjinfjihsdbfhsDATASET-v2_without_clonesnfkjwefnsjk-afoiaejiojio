//GPT-4o-mini DATASET v1.0 Category: Networking ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void error_handling(const char *message) {
    perror(message);
    exit(EXIT_FAILURE);
}

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    int bytes_read;

    // Send a welcome message to the client
    const char *welcome_message = "Welcome to the Echo Server!\n";
    send(client_socket, welcome_message, strlen(welcome_message), 0);

    while (1) {
        // Clear the buffer
        memset(buffer, 0, BUFFER_SIZE);
        
        // Read data from the client
        bytes_read = recv(client_socket, buffer, BUFFER_SIZE - 1, 0);
        if (bytes_read <= 0) {
            printf("Client disconnected or error occurred.\n");
            break;
        }
        
        // Display the received message
        printf("Received from client: %s", buffer);
        
        // Echo the received message back to the client
        send(client_socket, buffer, bytes_read, 0);
    }

    // Close the client socket
    close(client_socket);
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);

    // Create socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        error_handling("Socket creation failed");
    }

    // Initialize server address structure
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind socket to the port
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error_handling("Bind failed");
    }

    // Start listening for incoming connections
    if (listen(server_socket, 5) < 0) {
        error_handling("Listen failed");
    }

    printf("Server started on port %d. Waiting for connections...\n", PORT);

    // Main server loop
    while (1) {
        // Accept a client connection
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addr_len);
        if (client_socket < 0) {
            error_handling("Accept failed");
        }

        // Handle the client in the same thread
        printf("Client connected.\n");
        handle_client(client_socket);
    }

    // Close the server socket (never reached in this example)
    close(server_socket);

    return 0;
}