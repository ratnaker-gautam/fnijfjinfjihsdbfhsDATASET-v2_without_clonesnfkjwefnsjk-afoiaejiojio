//GPT-4o-mini DATASET v1.0 Category: Client Server Application ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

// Function to handle client connections
void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    int read_bytes;

    // Send welcome message to the client
    char *welcome_message = "Welcome to Ada Lovelace Server! Type 'exit' to disconnect.\n";
    send(client_socket, welcome_message, strlen(welcome_message), 0);

    // Loop to read client messages
    while ((read_bytes = read(client_socket, buffer, sizeof(buffer) - 1)) > 0) {
        buffer[read_bytes] = '\0'; // Null terminate the string
        printf("Received from client: %s", buffer);

        // Check for exit command
        if (strcmp(buffer, "exit\n") == 0) {
            printf("Client disconnected.\n");
            break;
        }

        // Echo message back to the client
        send(client_socket, buffer, read_bytes, 0);
    }

    close(client_socket);
}

// Main server function
int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);

    // Create socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set server address struct
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY; 
    server_addr.sin_port = htons(PORT);

    // Bind the socket
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(server_socket, 3) < 0) {
        perror("Listen failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }
    
    printf("Ada Lovelace Server is listening on port %d...\n", PORT);

    // Server loop to accept clients
    while (1) {
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addr_len);
        if (client_socket < 0) {
            perror("Accept failed");
            continue;
        }

        // Handle client connection in a separate function
        handle_client(client_socket);
    }

    // Close server socket (never reached in this infinite loop, but good practice)
    close(server_socket);
    return 0;
}