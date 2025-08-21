//GPT-4o-mini DATASET v1.0 Category: Networking ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE] = {0};
    ssize_t bytes_read;

    printf("✨ Client connected! Let's chat! ✨\n");

    while (1) {
        memset(buffer, 0, BUFFER_SIZE); // Clear the buffer
        bytes_read = read(client_socket, buffer, BUFFER_SIZE - 1);
        
        if (bytes_read <= 0) {
            printf("👋 Client disconnected, exiting chat...\n");
            break; // Exit loop if client disconnects
        }

        printf("📮 Received: %s", buffer);

        // Simple echo server: respond back with the same message
        send(client_socket, buffer, bytes_read, 0);
        printf("💬 Echoed: %s", buffer);
    }

    close(client_socket);
    printf("🔒 Socket closed. Goodbye! 🌟\n");
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);

    // Create socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("🚫 Socket creation failed");
        exit(EXIT_FAILURE);
    }
    printf("🌐 Socket created successfully! 🎉\n");

    // Prepare the sockaddr_in structure
    server_addr.sin_family = AF_INET; // IPv4
    server_addr.sin_addr.s_addr = INADDR_ANY; // Any incoming interface
    server_addr.sin_port = htons(PORT); // Port number in network byte order

    // Bind the socket
    if (bind(server_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("🚫 Bind failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }
    printf("🛠️ Binding successful! Listening on port %d...\n", PORT);

    // Start listening for incoming connections
    if (listen(server_socket, 3) < 0) {
        perror("🚫 Listen failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }
    printf("👂 Listening for clients... 🌟\n");

    while (1) {
        // Accept an incoming connection
        if ((client_socket = accept(server_socket, (struct sockaddr*)&client_addr, &addr_len)) < 0) {
            perror("🚫 Accept failed");
            close(server_socket);
            exit(EXIT_FAILURE);
        }
        printf("🎉 New client connected! Let the conversation begin!\n");

        // Handle the connected client
        handle_client(client_socket);
    }

    // Cleanup: Close the server socket (this line will not be reached)
    close(server_socket);
    return 0;
}