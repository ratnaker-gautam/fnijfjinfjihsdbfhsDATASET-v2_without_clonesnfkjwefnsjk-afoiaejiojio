//GPT-4o-mini DATASET v1.0 Category: TCP/IP Programming ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    int bytes_read;
    
    // Sending welcome message to client
    const char *welcome_message = "Welcome to the TCP Echo Server!\nSend your message (type 'exit' to quit):\n";
    send(client_socket, welcome_message, strlen(welcome_message), 0);

    while (1) {
        memset(buffer, 0, BUFFER_SIZE);
        // Read client's message
        bytes_read = read(client_socket, buffer, BUFFER_SIZE - 1);
        
        if (bytes_read <= 0) {
            perror("Read failed or client disconnected");
            break;
        }
        
        // Null-terminate the received data
        buffer[bytes_read] = '\0';
        
        // Remove the newline character received from client
        buffer[strcspn(buffer, "\n")] = 0;

        // Check if client wants to exit
        if (strcmp(buffer, "exit") == 0) {
            printf("Client requested to exit.\n");
            break;
        }
        
        // Echo back the message to client
        printf("Received: %s\n", buffer);
        send(client_socket, buffer, bytes_read, 0);
    }
    
    close(client_socket);
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);

    // Create socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set up server address structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind socket to the specified port
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    // Start listening for incoming connections
    if (listen(server_socket, 3) < 0) {
        perror("Listen failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    printf("Server is listening on port %d...\n", PORT);

    while (1) {
        // Accept incoming connection
        if ((client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addr_len)) < 0) {
            perror("Accept failed");
            continue; // Accept next connection
        }

        printf("New client connected.\n");

        // Handle client interaction in a separate function
        handle_client(client_socket);
    }

    // Clean up
    close(server_socket);
    return 0;
}