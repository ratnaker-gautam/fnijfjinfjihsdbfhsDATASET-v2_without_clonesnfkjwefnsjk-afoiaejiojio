//GPT-4o-mini DATASET v1.0 Category: Simple HTTP Proxy ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 4096

void handle_client(int client_sock) {
    char buffer[BUFFER_SIZE];
    memset(buffer, 0, BUFFER_SIZE);
    
    // Read the client's request
    int bytes_read = read(client_sock, buffer, sizeof(buffer) - 1);
    if (bytes_read <= 0) {
        perror("Failed to read from client");
        close(client_sock);
        return;
    }

    // Extract the target host and port from the request
    char method[16], host[128], path[128];
    int port = 80; // Default HTTP port
    sscanf(buffer, "%s http://%127[^:/]:%d/%127[^\n]", method, host, &port, path);

    // Connect to the target server
    int server_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sock < 0) {
        perror("Failed to create socket");
        close(client_sock);
        return;
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    inet_pton(AF_INET, host, &server_addr.sin_addr);

    // Connect to the server
    if (connect(server_sock, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection to server failed");
        close(server_sock);
        close(client_sock);
        return;
    }

    // Forward the request to the server
    write(server_sock, buffer, bytes_read);

    // Read the response from the server and send it to the client
    while ((bytes_read = read(server_sock, buffer, sizeof(buffer))) > 0) {
        write(client_sock, buffer, bytes_read);
    }

    // Clean up and close sockets
    close(server_sock);
    close(client_sock);
}

int main() {
    int server_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sock < 0) {
        perror("Failed to create socket");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket to the port
    if (bind(server_sock, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Failed to bind");
        close(server_sock);
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(server_sock, 10) < 0) {
        perror("Failed to listen");
        close(server_sock);
        exit(EXIT_FAILURE);
    }

    printf("Simple HTTP Proxy Server running on port %d\n", PORT);

    while (1) {
        // Accept incoming client connections
        int client_sock = accept(server_sock, NULL, NULL);
        if (client_sock < 0) {
            perror("Failed to accept connection");
            continue;
        }

        // Handle the client in a new thread or process
        handle_client(client_sock);
    }

    // Close the server socket
    close(server_sock);
    return 0;
}