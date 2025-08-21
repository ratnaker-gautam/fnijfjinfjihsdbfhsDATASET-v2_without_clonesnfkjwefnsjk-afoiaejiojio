//GPT-4o-mini DATASET v1.0 Category: Socket programming ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <errno.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void error_handling(const char *message) {
    perror(message);
    exit(EXIT_FAILURE);
}

void process_client_connection(int client_socket) {
    char buffer[BUFFER_SIZE];
    int bytes_read;

    // Welcome message
    const char *welcome_msg = "Welcome to the Knuth Server! You may type your message.";
    send(client_socket, welcome_msg, strlen(welcome_msg), 0);

    while (1) {
        memset(buffer, 0, sizeof(buffer));

        // Read message from client
        bytes_read = recv(client_socket, buffer, sizeof(buffer) - 1, 0);
        if (bytes_read <= 0) {
            if (bytes_read == 0) {
                printf("Client disconnected.\n");
            } else {
                error_handling("recv failed");
            }
            break;
        }

        buffer[bytes_read] = '\0'; // Null-terminate the received string
        printf("Client: %s\n", buffer);
        
        // Echo back the received message
        if (send(client_socket, buffer, bytes_read, 0) == -1) {
            error_handling("send failed");
        }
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
    if (server_socket < 0) {
        error_handling("Socket creation failed");
    }

    // Set up the server address structure
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error_handling("Failed to bind socket");
    }

    // Start listening for connections
    if (listen(server_socket, 5) < 0) {
        error_handling("Failed to listen");
    }

    printf("Knuth Server is running on port %d...\n", PORT);

    while (1) {
        // Accept a new client connection
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addr_len);
        if (client_socket < 0) {
            error_handling("Failed to accept connection");
        }

        printf("Connection established with client.\n");

        // Process the client connection in a separate function
        process_client_connection(client_socket);
    }

    // Cleanup (not reached in this example)
    close(server_socket);
    return 0;
}