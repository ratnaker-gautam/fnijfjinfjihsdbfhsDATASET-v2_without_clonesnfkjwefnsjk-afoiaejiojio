//GPT-4o-mini DATASET v1.0 Category: Socket programming ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    int bytes_read;

    // Send a cheerful welcome message to the client
    const char *welcome_message = "🎉 Welcome to the Cheerful Server! 🎉\nType 'exit' to disconnect.\n";
    send(client_socket, welcome_message, strlen(welcome_message), 0);

    // Chat loop with the client
    while (1) {
        memset(buffer, 0, sizeof(buffer));
        bytes_read = recv(client_socket, buffer, BUFFER_SIZE - 1, 0);
        
        if (bytes_read <= 0) {
            printf("😢 Client disconnected.\n");
            break;
        }
        
        printf("Client says: %s\n", buffer);

        // Check if the client wants to exit
        if (strncmp(buffer, "exit", 4) == 0) {
            printf("🥳 Client is leaving! Goodbye!\n");
            break;
        }

        // Echo back to the client
        send(client_socket, buffer, bytes_read, 0);
    }

    close(client_socket);
    printf("👋 Client socket closed!\n");
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);

    // Create the server socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("❌ Failed to create socket");
        exit(EXIT_FAILURE);
    }

    // Set up the server address structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("❌ Bind failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    // Start listening for clients
    if (listen(server_socket, MAX_CLIENTS) < 0) {
        perror("❌ Listen failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    printf("🌟 Cheerful Server is running on port %d! 🌟\n", PORT);
    printf("💌 Waiting for clients to connect...\n");

    // Main server loop
    while (1) {
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addr_len);
        if (client_socket < 0) {
            perror("❌ Accept failed");
            continue;
        }

        printf("🎉 A new client has connected! 🎉\n");
        handle_client(client_socket);
    }

    // Close the server socket (not reached in this example)
    close(server_socket);
    return 0;
}