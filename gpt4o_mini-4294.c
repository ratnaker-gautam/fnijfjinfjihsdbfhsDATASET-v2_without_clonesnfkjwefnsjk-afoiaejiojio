//GPT-4o-mini DATASET v1.0 Category: Simple HTTP Proxy ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8888
#define BUFFER_SIZE 4096

void error(const char *msg) {
    perror(msg);
    exit(1);
}

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    char method[10], url[256], protocol[10];
    
    // Read the incoming request
    int read_size = read(client_socket, buffer, sizeof(buffer)-1);
    if (read_size < 0) {
        error("Failed to read from client");
    }
    
    buffer[read_size] = '\0';
    printf("Received Request:\n%s\n", buffer);
    
    // Parse the HTTP request line
    sscanf(buffer, "%s %s %s", method, url, protocol);
    
    // Remove "http://" from URL if present
    char *hostname = url + 7; // Skip "http://"
    char *path = strchr(hostname, '/');
    if (path != NULL) {
        *path = '\0'; // Null terminate hostname
        path++; // Move one character after null terminator
    } else {
        path = ""; // No path, set to empty string
    }
    
    // Resolve the host
    struct sockaddr_in server_addr;
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        error("Could not create socket");
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(80); // HTTP port
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1"); // Using loopback for the same machine (modify for real)

    // Establish connection to the target server
    if (connect(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error("Connection failed");
    }

    // Create the HTTP request to send to the target server
    char request[BUFFER_SIZE];
    snprintf(request, sizeof(request), "%s %s HTTP/1.0\r\nHost: %s\r\n\r\n", method, path, hostname);
    
    // Forward the request to the server
    write(server_socket, request, strlen(request));

    // Read the response from the server and send it back to the client
    while ((read_size = read(server_socket, buffer, sizeof(buffer) - 1)) > 0) {
        buffer[read_size] = '\0';
        write(client_socket, buffer, read_size);
    }

    // Clean up
    close(server_socket);
    close(client_socket);
}

int main() {
    int proxy_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);

    // Create the listening socket
    proxy_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (proxy_socket < 0) {
        error("Could not create socket");
    }

    // Setup the server address struct
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY; // Listen on all interfaces
    server_addr.sin_port = htons(PORT);

    // Bind to the port
    if (bind(proxy_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error("Binding failed");
    }

    // Listen for incoming connections
    listen(proxy_socket, 5);
    printf("Proxy server is listening on port %d\n", PORT);

    // Main server loop
    while (1) {
        client_socket = accept(proxy_socket, (struct sockaddr *)&client_addr, &client_len);
        if (client_socket < 0) {
            error("Failed to accept connection");
        }
        
        handle_client(client_socket);
    }

    // Clean up
    close(proxy_socket);
    return 0;
}