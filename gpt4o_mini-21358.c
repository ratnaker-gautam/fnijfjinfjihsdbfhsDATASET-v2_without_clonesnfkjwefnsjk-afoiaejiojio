//GPT-4o-mini DATASET v1.0 Category: Simple HTTP Proxy ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define BUFFER_SIZE 8192 // Define buffer size for data transfer
#define PORT 8080        // Define port for the proxy server

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    memset(buffer, 0, BUFFER_SIZE);
    
    // Read request from the client
    int bytes_received = read(client_socket, buffer, sizeof(buffer));
    if (bytes_received <= 0) {
        perror("Failed to read from client");
        close(client_socket);
        return;
    }

    // Extract the requested URL from the HTTP request
    char method[10], url[256], http_version[10];
    sscanf(buffer, "%s %s %s", method, url, http_version);

    // Determine if URL is valid for forwarding
    if (strncmp(method, "GET", 3) != 0) {
        const char *error_message = "HTTP/1.1 501 Not Implemented\r\n\r\n";
        write(client_socket, error_message, strlen(error_message));
        close(client_socket);
        return;
    }

    // Find the actual host to connect to
    char host[256];
    sscanf(url, "http://%[^/]", host);

    // Create a socket for connecting to the destination server
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Failed to create socket");
        close(client_socket);
        return;
    }

    // Set up the server address structure
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(80);
    server_addr.sin_addr.s_addr = inet_addr(host); // Here we're using inet_addr()

    // Connect to the server
    if (connect(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Failed to connect to server");
        close(server_socket);
        close(client_socket);
        return;
    }

    // Forward the request to the server
    write(server_socket, buffer, bytes_received);

    // Read the response from the server and send it back to the client
    while ((bytes_received = read(server_socket, buffer, sizeof(buffer))) > 0) {
        write(client_socket, buffer, bytes_received);
    }

    // Close the sockets
    close(server_socket);
    close(client_socket);
}

int main() {
    int proxy_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (proxy_socket < 0) {
        perror("Failed to create socket");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in proxy_addr;
    proxy_addr.sin_family = AF_INET;
    proxy_addr.sin_port = htons(PORT);
    proxy_addr.sin_addr.s_addr = INADDR_ANY; // Listen on all available interfaces

    // Bind the socket
    if (bind(proxy_socket, (struct sockaddr *)&proxy_addr, sizeof(proxy_addr)) < 0) {
        perror("Failed to bind socket");
        close(proxy_socket);
        exit(EXIT_FAILURE);
    }

    // Start listening for client connections
    if (listen(proxy_socket, 10) < 0) {
        perror("Failed to listen on socket");
        close(proxy_socket);
        exit(EXIT_FAILURE);
    }

    printf("Proxy server listening on port %d\n", PORT);

    while (1) {
        // Accept a new client connection
        int client_socket = accept(proxy_socket, NULL, NULL);
        if (client_socket < 0) {
            perror("Failed to accept client connection");
            continue; // Skip to the next iteration on failure
        }

        // Handle the client in a new function
        handle_client(client_socket);
    }

    // Close the proxy socket when finished (though this won't happen here)
    close(proxy_socket);
    return 0;
}