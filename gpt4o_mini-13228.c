//GPT-4o-mini DATASET v1.0 Category: TCP/IP Programming ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <errno.h>

#define PORT 8080
#define BUF_SIZE 1024
#define BACKLOG 10

void error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

void serve_client(int client_socket) {
    char buffer[BUF_SIZE];
    int n;

    while ((n = read(client_socket, buffer, sizeof(buffer) - 1)) > 0) {
        buffer[n] = '\0';  // Null-terminate the string
        printf("Client: %s", buffer);
        
        // Echo the data back to the client
        if (write(client_socket, buffer, n) < 0) {
            error("Failed to send data to client");
        }
    }

    if (n < 0) {
        error("Error reading from socket");
    }

    close(client_socket);
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len;

    // Create socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        error("Socket creation failed");
    }
    printf("Server socket created successfully...\n");

    // Fill server information
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error("Bind failed");
    }
    printf("Binding success on port %d...\n", PORT);

    // Listen for incoming connections
    if (listen(server_socket, BACKLOG) < 0) {
        error("Listen failed");
    }
    printf("Listening for connections...\n");

    client_len = sizeof(client_addr);
    while (1) {
        // Accept incoming connections
        if ((client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_len)) < 0) {
            error("Accept failed");
        }
        printf("Accepted connection from client\n");
        
        // Serve the client
        serve_client(client_socket);
    }

    // Close the server socket (should never reach this point in a real server)
    close(server_socket);
    printf("Server shutting down...\n");
    return 0;
}