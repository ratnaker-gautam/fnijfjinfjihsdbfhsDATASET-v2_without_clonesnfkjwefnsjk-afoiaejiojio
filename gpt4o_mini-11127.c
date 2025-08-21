//GPT-4o-mini DATASET v1.0 Category: Socket programming ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8888
#define BUFFER_SIZE 1024

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    int bytes_read;

    // Greet the client with an artistic message
    const char *greeting = "🎨 Welcome to the Artistic Echo Server! 🎨\n";
    send(client_socket, greeting, strlen(greeting), 0);

    // Keep listening for client messages
    while ((bytes_read = recv(client_socket, buffer, BUFFER_SIZE - 1, 0)) > 0) {
        buffer[bytes_read] = '\0'; // Null-terminate the received string
        printf("🎭 Received from client: %s\n", buffer);

        // Create an artistic response by reversing the message
        size_t len = strlen(buffer);
        char reversed[BUFFER_SIZE];
        for (int i = 0; i < len; i++) {
            reversed[i] = buffer[len - 1 - i];
        }
        reversed[len] = '\0'; // Null-terminate the reversed string

        // Send the reversed message back to the client
        send(client_socket, reversed, strlen(reversed), 0);
        printf("🎨 Sent to client: %s\n", reversed);
    }

    if (bytes_read == -1) {
        perror("Error reading from socket");
    }

    close(client_socket);
    printf("🖌️ Client disconnected. Waiting for new clients...\n");
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);

    // Create a socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("Failed to create socket");
        return EXIT_FAILURE;
    }

    // Create a spectacular artistic address for our server
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("Failed to bind socket");
        close(server_socket);
        return EXIT_FAILURE;
    }

    // Listen for connections
    if (listen(server_socket, 5) == -1) {
        perror("Failed to listen on socket");
        close(server_socket);
        return EXIT_FAILURE;
    }
    
    printf("🌟 Artistry in the air! Listening on port %d...\n", PORT);

    // Accept clients in a creative way
    while (1) {
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addr_len);
        if (client_socket == -1) {
            perror("Failed to accept client");
            continue; // Skip to next iteration
        }

        printf("🎉 A new client has joined the gallery!\n");
        handle_client(client_socket);
    }

    // Close server socket before exiting (not reachable in this loop)
    close(server_socket);
    return EXIT_SUCCESS;
}