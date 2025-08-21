//GPT-4o-mini DATASET v1.0 Category: TCP/IP Programming ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8888
#define BUFFER_SIZE 1024

void error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    int bytes_read;

    // Send greeting to the client
    const char *greeting = "Welcome to the Retro TCP/IP Server!\n";
    send(client_socket, greeting, strlen(greeting), 0);
    
    while ((bytes_read = read(client_socket, buffer, sizeof(buffer)-1)) > 0) {
        buffer[bytes_read] = '\0'; // Null-terminate the buffer
        printf("Received: %s", buffer);
        
        // Echo the received message back to the client
        send(client_socket, buffer, bytes_read, 0);
    }

    if (bytes_read < 0) {
        error("Error reading from socket");
    }

    close(client_socket);
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_len = sizeof(client_addr);

    // Create socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        error("Cannot create socket");
    }

    // Set up the server address structure
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY; // Accept connections from any IP
    server_addr.sin_port = htons(PORT); // Port to listen on

    // Bind the socket to the specified address and port
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error("Bind failed");
    }

    // Listen for incoming connections
    if (listen(server_socket, 5) < 0) {
        error("Listen failed");
    }

    printf("Server running on port %d...\n", PORT);
    
    while (1) {
        // Accept an incoming connection
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_addr_len);
        if (client_socket < 0) {
            error("Accept failed");
        }

        printf("Client connected!\n");
        
        // Handle the client in a separate function
        handle_client(client_socket);
        printf("Client disconnected.\n");
    }

    // Close the server socket (will never reach here in this example)
    close(server_socket);
    
    return 0;
}