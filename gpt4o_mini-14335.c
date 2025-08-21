//GPT-4o-mini DATASET v1.0 Category: Simple HTTP Proxy ; Style: active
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
    char method[10], url[BUFFER_SIZE], protocol[10], host[BUFFER_SIZE];
    int bytes_read;

    // Read the request from the client
    bytes_read = read(client_socket, buffer, BUFFER_SIZE - 1);
    if (bytes_read < 0) {
        perror("Failed to read from client");
        close(client_socket);
        return;
    }
    buffer[bytes_read] = '\0';

    // Parse the request line
    sscanf(buffer, "%s %s %s", method, url, protocol);
    
    // Extract the host from the URL
    if (strstr(url, "http://") == url) {
        sscanf(url + 7, "%[^:/]", host); // Get the host before the next /
    } else {
        strncpy(host, url, sizeof(host));
        host[sizeof(host) - 1] = '\0';
    }
    
    // Create a socket to connect to the web server
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Failed to create socket");
        close(client_socket);
        return;
    }
    
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(80);
    server_addr.sin_addr.s_addr = inet_addr(host);

    if (connect(server_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection to server failed");
        close(client_socket);
        close(server_socket);
        return;
    }

    // Forward the request to the server
    write(server_socket, buffer, bytes_read);

    // Read the response from the server and send it back to the client
    while ((bytes_read = read(server_socket, buffer, BUFFER_SIZE)) > 0) {
        write(client_socket, buffer, bytes_read);
    }
    
    if (bytes_read < 0) {
        perror("Failed to read from server");
    }

    // Clean up
    close(server_socket);
    close(client_socket);
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_len = sizeof(client_addr);

    // Create a socket for the proxy server
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Failed to create socket");
        exit(EXIT_FAILURE);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY; // Listen on all interfaces
    server_addr.sin_port = htons(PORT);

    // Bind the socket
    if (bind(server_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Failed to bind");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(server_socket, 5) < 0) {
        perror("Failed to listen");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    printf("Simple HTTP Proxy Server running on port %d\n", PORT);

    while (1) {
        // Accept a connection from a client
        client_socket = accept(server_socket, (struct sockaddr*)&client_addr, &client_addr_len);
        if (client_socket < 0) {
            perror("Failed to accept connection");
            continue;
        }

        // Handle the client in a new function
        handle_client(client_socket);
    }

    // Clean up
    close(server_socket);
    return 0;
}