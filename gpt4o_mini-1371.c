//GPT-4o-mini DATASET v1.0 Category: Client Server Application ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <errno.h>

#define PORT 8080
#define MAX_CLIENTS 5
#define BUFFER_SIZE 1024

// Function prototypes
void handle_client(int client_socket);
void error_handling(const char *message);

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_size;

    // Create socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        error_handling("Server socket creation failed");
    }

    // Prepare the sockaddr_in structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error_handling("Binding failed");
    }

    // Listen for incoming connections
    if (listen(server_socket, MAX_CLIENTS) < 0) {
        error_handling("Listening failed");
    }

    printf("Server is listening on port %d...\n", PORT);

    // Main server loop
    while (1) {
        addr_size = sizeof(client_addr);

        // Accept connection from a client
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addr_size);
        if (client_socket < 0) {
            perror("Client acceptance failed");
            continue;
        }

        printf("Client connected: %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        // Handle client in a separate function
        handle_client(client_socket);
    }

    // Close the server socket
    close(server_socket);
    return 0;
}

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    int bytes_received;

    // Greet the client
    const char *greeting = "Welcome to the Echo Server! Type 'exit' to disconnect.\n";
    send(client_socket, greeting, strlen(greeting), 0);

    // Echo loop
    while (1) {
        memset(buffer, 0, BUFFER_SIZE);
        bytes_received = recv(client_socket, buffer, BUFFER_SIZE, 0);
        if (bytes_received <= 0) {
            printf("Client disconnected or error occurred\n");
            break;
        }

        // Print received message
        printf("Received: %s", buffer);

        // Exit condition
        if (strncmp(buffer, "exit", 4) == 0) {
            printf("Client requested disconnection\n");
            break;
        }

        // Echo the message back to the client
        send(client_socket, buffer, bytes_received, 0);
    }

    // Close client socket
    close(client_socket);
    printf("Client disconnected.\n");
}

void error_handling(const char *message) {
    perror(message);
    exit(EXIT_FAILURE);
}