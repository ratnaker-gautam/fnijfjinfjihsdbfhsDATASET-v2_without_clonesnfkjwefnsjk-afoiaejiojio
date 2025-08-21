//GPT-4o-mini DATASET v1.0 Category: Simple HTTP Proxy ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 4096

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    memset(buffer, 0, BUFFER_SIZE);

    // Receive HTTP request from client
    ssize_t bytes_received = recv(client_socket, buffer, sizeof(buffer) - 1, 0);
    if (bytes_received < 0) {
        perror("Error reading from socket");
        close(client_socket);
        return;
    }

    // Extract the target host and port from the HTTP request
    char *host_start = strstr(buffer, "Host: ");
    if (!host_start) {
        fprintf(stderr, "Invalid HTTP request, missing Host\n");
        close(client_socket);
        return;
    }
    
    host_start += 6; // Move past "Host: "
    char *host_end = strstr(host_start, "\r\n");
    if (!host_end) {
        fprintf(stderr, "Invalid HTTP request, malformed Host\n");
        close(client_socket);
        return;
    }

    size_t host_length = host_end - host_start;
    char host[256];
    strncpy(host, host_start, host_length);
    host[host_length] = '\0';

    // Default the port to 80 if not specified
    int port = 80;
    char *port_start = strchr(host, ':');
    if (port_start) {
        *port_start = '\0'; // terminate hostname string
        port = atoi(port_start + 1);
    }

    // Establish a connection to the target server
    int target_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (target_socket < 0) {
        perror("Error creating target socket");
        close(client_socket);
        return;
    }

    struct sockaddr_in target_address;
    memset(&target_address, 0, sizeof(target_address));
    target_address.sin_family = AF_INET;
    target_address.sin_port = htons(port);
    if (inet_pton(AF_INET, host, &target_address.sin_addr) <= 0) {
        perror("Invalid address or address not supported");
        close(target_socket);
        close(client_socket);
        return;
    }

    // Connect to target server
    if (connect(target_socket, (struct sockaddr *)&target_address, sizeof(target_address)) < 0) {
        perror("Connection to target server failed");
        close(target_socket);
        close(client_socket);
        return;
    }

    // Relay the client's request to the target server
    send(target_socket, buffer, bytes_received, 0);

    // Receive the response from the target server
    while (1) {
        memset(buffer, 0, BUFFER_SIZE);
        ssize_t bytes_received = recv(target_socket, buffer, BUFFER_SIZE - 1, 0);
        if (bytes_received <= 0) {
            break; // Connection closed or error
        }

        // Relay the response back to the client
        send(client_socket, buffer, bytes_received, 0);
    }

    // Cleanup: close sockets
    close(target_socket);
    close(client_socket);
}

int main() {
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Error creating server socket");
        return EXIT_FAILURE;
    }

    struct sockaddr_in server_address;
    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY; // Bind to any available interface
    server_address.sin_port = htons(PORT);

    if (bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
        perror("Binding failed");
        close(server_socket);
        return EXIT_FAILURE;
    }

    if (listen(server_socket, 5) < 0) {
        perror("Listening failed");
        close(server_socket);
        return EXIT_FAILURE;
    }

    printf("Proxy server running on port %d\n", PORT);

    while (1) {
        // Accept incoming connections
        int client_socket = accept(server_socket, NULL, NULL);
        if (client_socket < 0) {
            perror("Accepted connection failed");
            continue; // Proceed to the next connection
        }

        // Handle client connection in a separate function
        handle_client(client_socket);
    }

    // Cleanup: close server socket
    close(server_socket);
    return EXIT_SUCCESS;
}