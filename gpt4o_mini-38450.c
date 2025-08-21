//GPT-4o-mini DATASET v1.0 Category: Simple HTTP Proxy ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 4096

void error(const char *msg) {
    perror(msg);
    exit(1);
}

// Function to handle the HTTP request
void handle_request(int client_socket) {
    char buffer[BUFFER_SIZE];
    char method[16], url[256], protocol[16];
    
    // Read the request from the client
    int bytes_received = read(client_socket, buffer, sizeof(buffer) - 1);
    if (bytes_received < 0) {
        error("Error reading request from client");
    }

    buffer[bytes_received] = '\0'; // Null terminate the buffer

    // Parse the request line
    sscanf(buffer, "%s %s %s", method, url, protocol);
    printf("Request: %s %s %s\n", method, url, protocol);

    // Extract host and port from URL
    char host[256];
    int port = 80;  // Default HTTP port
    sscanf(url, "http://%255[^:/]:%d", host, &port);
    if (port == 0) { // If no port specified, assume default port 80
        sscanf(url, "http://%255[^/]", host);
    }
    
    // Create a socket to connect to the desired server
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        error("Error creating socket to server");
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    if (inet_pton(AF_INET, host, &server_addr.sin_addr) <= 0) {
        error("Invalid address/ Address not supported");
    }

    // Connect to the server
    if (connect(server_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        error("Connection to server failed");
    }
    
    // Forward the request to the server
    write(server_socket, buffer, bytes_received);

    // Read the server's response
    while ((bytes_received = read(server_socket, buffer, sizeof(buffer))) > 0) {
        write(client_socket, buffer, bytes_received);
    }

    if (bytes_received < 0) {
        error("Error reading response from server");
    }

    // Close the sockets
    close(server_socket);
    close(client_socket);
}

// Main function to start the HTTP proxy
int main() {
    int proxy_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (proxy_socket < 0) {
        error("Error creating proxy socket");
    }

    struct sockaddr_in proxy_addr;
    memset(&proxy_addr, 0, sizeof(proxy_addr));
    proxy_addr.sin_family = AF_INET;
    proxy_addr.sin_addr.s_addr = INADDR_ANY; // Listen on all available interfaces
    proxy_addr.sin_port = htons(PORT);

    // Bind the proxy socket
    if (bind(proxy_socket, (struct sockaddr*)&proxy_addr, sizeof(proxy_addr)) < 0) {
        error("Error binding proxy socket");
    }

    // Start listening for connections
    if (listen(proxy_socket, 5) < 0) {
        error("Error listening on proxy socket");
    }
    
    printf("Simple HTTP Proxy Server listening on port %d\n", PORT);
    
    while (1) {
        struct sockaddr_in client_addr;
        socklen_t client_len = sizeof(client_addr);
        int client_socket = accept(proxy_socket, (struct sockaddr*)&client_addr, &client_len);
        if (client_socket < 0) {
            error("Error accepting client connection");
        }

        // Handle the HTTP request in a separate function
        handle_request(client_socket);
    }

    // Close the proxy socket (never reached in this example)
    close(proxy_socket);
    return 0;
}