//GPT-4o-mini DATASET v1.0 Category: TCP/IP Programming ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void handle_client(int client_socket);
void error(const char *msg);

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_len = sizeof(client_addr);
    
    // Create the socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        error("Failed to create socket");
    }

    // Define server address structure
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket
    if (bind(server_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        error("Failed to bind");
    }

    // Listen for incoming connections
    if (listen(server_socket, 5) < 0) {
        error("Failed to listen");
    }

    printf("🌌 The server is up and running at port %d 🌌\n", PORT);
    
    while(1) {
        // Accept a new client connection
        client_socket = accept(server_socket, (struct sockaddr*)&client_addr, &client_addr_len);
        if (client_socket < 0) {
            error("Failed to accept client");
        }
        
        // Handle client request in a separate function
        handle_client(client_socket);
    }

    // Close the server socket (unreachable code but good practice)
    close(server_socket);
    return 0;
}

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    ssize_t bytes_read;

    // Send welcome message to the client
    const char *welcome_msg = "🌌 Welcome to the Visionary Server 🌌\n";
    send(client_socket, welcome_msg, strlen(welcome_msg), 0);

    // Read messages from the client
    while ((bytes_read = recv(client_socket, buffer, sizeof(buffer) - 1, 0)) > 0) {
        buffer[bytes_read] = '\0'; // Null terminate to make it a valid C string
        printf("🌠 Client sent: %s\n", buffer);
        
        // Echo the message back to the client
        send(client_socket, buffer, bytes_read, 0);
    }

    if (bytes_read < 0) {
        perror("Error in recv");
    }

    printf("🛸 Client has disconnected.\n");
    close(client_socket);
}

void error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}