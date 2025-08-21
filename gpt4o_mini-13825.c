//GPT-4o-mini DATASET v1.0 Category: Simple HTTP Proxy ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define PORT 8080
#define BUFFER_SIZE 8192

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    memset(buffer, 0, BUFFER_SIZE);
    
    // Read the request from the client
    ssize_t bytes_read = read(client_socket, buffer, sizeof(buffer) - 1);
    if (bytes_read < 0) {
        perror("Failed to read from socket");
        close(client_socket);
        return;
    }

    // Parse the request
    char method[16], url[256], protocol[16];
    sscanf(buffer, "%s %s %s", method, url, protocol);
  
    // Find the hostname and port in the URL
    char host[256];
    int port = 80;
    sscanf(url, "http://%255[^:/]:%d", host, &port);

    // If no port was specified, default to 80
    if (strchr(url, ':') == NULL) {
        sscanf(url, "http://%255[^/]", host);
        port = 80;
    }

    // Create a socket to connect to the target server
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Failed to create socket");
        close(client_socket);
        return;
    }

    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    server_addr.sin_addr.s_addr = inet_addr(host);

    // Connect to the target server
    if (connect(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Failed to connect to server");
        close(server_socket);
        close(client_socket);
        return;
    }

    // Send the request to the server
    write(server_socket, buffer, bytes_read);
    
    // Read the response from the server
    while ((bytes_read = read(server_socket, buffer, sizeof(buffer) - 1)) > 0) {
        // Forward the response back to the client
        write(client_socket, buffer, bytes_read);
    }

    // Clean up sockets
    close(server_socket);
    close(client_socket);
}

int main() {
    int proxy_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (proxy_socket < 0) {
        perror("Failed to create proxy socket");
        exit(EXIT_FAILURE);
    }

    // Bind the proxy socket to the desired port
    struct sockaddr_in proxy_addr;
    proxy_addr.sin_family = AF_INET;
    proxy_addr.sin_port = htons(PORT);
    proxy_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(proxy_socket, (struct sockaddr *)&proxy_addr, sizeof(proxy_addr)) < 0) {
        perror("Failed to bind socket");
        close(proxy_socket);
        exit(EXIT_FAILURE);
    }

    if (listen(proxy_socket, 10) < 0) {
        perror("Failed to listen on socket");
        close(proxy_socket);
        exit(EXIT_FAILURE);
    }

    printf("Simple HTTP Proxy Server running on port %d...\n", PORT);
    
    while (1) {
        struct sockaddr_in client_addr;
        socklen_t client_len = sizeof(client_addr);
        int client_socket = accept(proxy_socket, (struct sockaddr *)&client_addr, &client_len);
        
        if (client_socket < 0) {
            perror("Failed to accept client connection");
            continue;
        }

        // Handle the client in a separate function
        handle_client(client_socket);
    }

    close(proxy_socket);
    return 0;
}