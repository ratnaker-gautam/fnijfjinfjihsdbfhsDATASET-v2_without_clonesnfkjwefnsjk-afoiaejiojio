//GPT-4o-mini DATASET v1.0 Category: Simple HTTP Proxy ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define PORT 8080
#define BUFFER_SIZE 4096

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    memset(buffer, 0, BUFFER_SIZE);
    
    // Read the request from the client
    ssize_t bytes_received = read(client_socket, buffer, sizeof(buffer) - 1);
    if (bytes_received <= 0) {
        perror("Failed to read from client");
        close(client_socket);
        return;
    }
    
    // Print received request
    printf("Received request:\n%s\n", buffer);
    
    // Parse the request to find the target host and port
    char method[16], host[256], path[256];
    int port = 80; // default HTTP port
    sscanf(buffer, "%s http://%[^:]:%d%s", method, host, &port, path);

    // Create a socket to connect to the target host
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Socket creation failed");
        close(client_socket);
        return;
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    
    // Convert host to binary form
    if (inet_pton(AF_INET, host, &server_addr.sin_addr) <= 0) {
        perror("Invalid address or address not supported");
        close(client_socket);
        return;
    }

    // Connect to the target server
    if (connect(server_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection to the target server failed");
        close(client_socket);
        close(server_socket);
        return;
    }

    // Forward the request to the target server
    write(server_socket, buffer, bytes_received);
    
    // Read the response from the target server
    while ((bytes_received = read(server_socket, buffer, sizeof(buffer))) > 0) {
        // Send the response back to the client
        write(client_socket, buffer, bytes_received);
    }

    close(server_socket);
    close(client_socket);
    printf("Connection closed\n");
}

int main() {
    int server_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);

    // Create a socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Could not create socket");
        exit(EXIT_FAILURE);
    }

    // Set up the server address structure
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket to the port
    if (bind(server_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(server_socket, 5) < 0) {
        perror("Listen failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    printf("HTTP Proxy Server started on port %d\n", PORT);

    // Accept incoming connections
    while (1) {
        int client_socket = accept(server_socket, (struct sockaddr*)&client_addr, &client_len);
        if (client_socket < 0) {
            perror("Failed to accept connection");
            continue;
        }

        // Handle the client in a separate function
        handle_client(client_socket);
    }

    close(server_socket);
    return 0;
}