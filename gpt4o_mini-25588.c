//GPT-4o-mini DATASET v1.0 Category: Simple HTTP Proxy ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define PORT 8080
#define BUFFER_SIZE 8192

void error(const char *msg) {
    perror(msg);
    exit(1);
}

void handle_request(int client_socket) {
    char buffer[BUFFER_SIZE];
    char *method, *url, *version;
    char hostname[256];
    int port = 80; // default port for HTTP
    char request[BUFFER_SIZE];

    // Read the client's request
    memset(buffer, 0, BUFFER_SIZE);
    int received = read(client_socket, buffer, BUFFER_SIZE - 1);
    if (received < 0) {
        error("Failed to read from client");
    }

    // Parse the request
    sscanf(buffer, "%s %s %s", method, url, version);
    
    // Get the hostname from URL
    if (strncmp(url, "http://", 7) == 0) {
        url += 7; // Skip http://
    }
    if (sscanf(url, "%[^:/]:%d", hostname, &port) != 2) {
        sscanf(url, "%[^:/]", hostname);
    }

    // Prepare request to send to the target server
    snprintf(request, sizeof(request), "%s %s %s\r\nHost: %s\r\n\r\n", method, url, version, hostname);

    // Connect to target server
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        error("Failed to create socket");
    }

    struct sockaddr_in server_address;
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(port);
    server_address.sin_addr.s_addr = inet_addr(hostname);

    if (connect(server_socket, (struct sockaddr*)&server_address, sizeof(server_address)) < 0) {
        error("Failed to connect to server");
    }

    // Forward the request to the server
    write(server_socket, request, strlen(request));

    // Read the server's response and send it back to the client
    while ((received = read(server_socket, buffer, BUFFER_SIZE - 1)) > 0) {
        write(client_socket, buffer, received);
    }

    // Close sockets
    close(server_socket);
    close(client_socket);
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_address, client_address;
    socklen_t client_length = sizeof(client_address);

    // Create socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        error("Could not create socket");
    }

    // Setup the server address structure
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(PORT);

    // Bind the socket
    if (bind(server_socket, (struct sockaddr*)&server_address, sizeof(server_address)) < 0) {
        error("Binding failed");
    }

    // Listen for incoming connections
    listen(server_socket, 5);
    printf("Proxy server is listening on port %d...\n", PORT);

    // Main loop to accept and handle client requests
    while (1) {
        client_socket = accept(server_socket, (struct sockaddr*)&client_address, &client_length);
        if (client_socket < 0) {
            error("Accept failed");
        }
        printf("Accepted connection from client...\n");

        handle_request(client_socket);
    }

    // Close the server socket (we won't actually reach this code)
    close(server_socket);
    return 0;
}