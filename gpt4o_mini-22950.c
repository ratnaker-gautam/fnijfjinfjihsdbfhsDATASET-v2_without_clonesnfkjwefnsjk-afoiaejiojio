//GPT-4o-mini DATASET v1.0 Category: Simple HTTP Proxy ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 8192
#define PORT 8080

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    
    // Reading the request from the client
    ssize_t bytes_read = read(client_socket, buffer, sizeof(buffer) - 1);
    if (bytes_read < 0) {
        perror("Failed to read request");
        close(client_socket);
        return;
    }
    
    buffer[bytes_read] = '\0'; // Null-terminate the buffer

    // Parse the request to get the target hostname and port
    char method[16], url[256], version[16];
    sscanf(buffer, "%s %s %s", method, url, version);
    
    // Extract host and path from the URL
    char host[256];
    int port = 80; // Default HTTP port
    char path[256];

    if (sscanf(url, "http://%255[^:]:%d/%255[^\n]", host, &port, path) < 2) {
        if (sscanf(url, "http://%255[^/]%255[^\n]", host, path) < 1) {
            fprintf(stderr, "URL Parsing Error\n");
            close(client_socket);
            return;
        }
    } else {
        // If the URL has both host and port
        snprintf(path, sizeof(path), "%s", url); // Keep the full URL for later use
    }

    // Establish a connection to the desired server
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Socket creation failed");
        close(client_socket);
        return;
    }

    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    server_addr.sin_addr.s_addr = inet_addr(host);

    if (connect(server_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection to server failed");
        close(client_socket);
        close(server_socket);
        return;
    }

    // Forwarding the request to the server
    write(server_socket, buffer, bytes_read);

    // Prepare to read the response from the server
    while ((bytes_read = read(server_socket, buffer, sizeof(buffer) - 1)) > 0) {
        buffer[bytes_read] = '\0'; // Null-terminate
        // Send the response back to the client
        write(client_socket, buffer, bytes_read);
    }

    // Handling reading errors
    if (bytes_read < 0) {
        perror("Failed to read response from server");
    }

    // Close all sockets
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
    proxy_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(proxy_socket, (struct sockaddr*)&proxy_addr, sizeof(proxy_addr)) < 0) {
        perror("Binding failed");
        close(proxy_socket);
        exit(EXIT_FAILURE);
    }

    if (listen(proxy_socket, 10) < 0) {
        perror("Listening failed");
        close(proxy_socket);
        exit(EXIT_FAILURE);
    }

    printf("Simple HTTP Proxy Server running on port %d\n", PORT);

    while (1) {
        // Accepting a new client connection
        int client_socket = accept(proxy_socket, NULL, NULL);
        if (client_socket < 0) {
            perror("Failed to accept client connection");
            continue; // Handle next connection
        }

        // Handling the client in a new function
        handle_client(client_socket);
    }

    // Close the proxy server socket (unreachable, but good practice)
    close(proxy_socket);
    return 0;
}