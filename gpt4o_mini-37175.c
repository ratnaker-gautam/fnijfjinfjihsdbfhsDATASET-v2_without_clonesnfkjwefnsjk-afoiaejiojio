//GPT-4o-mini DATASET v1.0 Category: Simple HTTP Proxy ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 8192

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    struct sockaddr_in server_addr;
    int server_socket;

    // For simplicity, we assume the proxy is acting on port 80
    const char *target_host = "127.0.0.1"; 
    int target_port = 80;

    // Create a socket for the server
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Error creating socket for server");
        close(client_socket);
        return;
    }

    // Set up the server address structure
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(target_port);
    
    // Convert target host IP
    if (inet_pton(AF_INET, target_host, &server_addr.sin_addr) <= 0) {
        perror("Invalid address or Address not supported");
        close(server_socket);
        close(client_socket);
        return;
    }

    // Connect to target server
    if (connect(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection to the target server failed");
        close(server_socket);
        close(client_socket);
        return;
    }

    // Read the request from the client
    ssize_t bytes_read = read(client_socket, buffer, BUFFER_SIZE);
    if (bytes_read > 0) {
        printf("Received request from client:\n%s\n", buffer);

        // Send the request to the server
        send(server_socket, buffer, bytes_read, 0);

        // Receive the response from the server
        while ((bytes_read = read(server_socket, buffer, BUFFER_SIZE)) > 0) {
            // Send the server's response back to the client
            send(client_socket, buffer, bytes_read, 0);
        }
    } else {
        perror("Error reading request from client");
    }

    // Close sockets
    close(server_socket);
    close(client_socket);
}

int main(int argc, char *argv[]) {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    int port = 8080;

    // Create a socket for the proxy server
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Error creating socket");
        exit(EXIT_FAILURE);
    }

    // Set the server address structure
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(port);

    // Bind the socket
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Binding failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(server_socket, 5) < 0) {
        perror("Failed to listen");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    printf("Proxy server listening on port %d...\n", port);

    // Main loop to accept client connections
    while (1) {
        // Accept a new client connection
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_len);
        if (client_socket < 0) {
            perror("Failed to accept client connection");
            continue;
        }

        // Handle the client connection in a new function
        handle_client(client_socket);
    }

    // Close the server socket (will never reach here in this infinite loop)
    close(server_socket);
    return 0;
}