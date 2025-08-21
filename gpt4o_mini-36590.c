//GPT-4o-mini DATASET v1.0 Category: Simple HTTP Proxy ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <errno.h>

#define PORT 8080
#define BUFFER_SIZE 4096

void error(const char *msg) {
    perror(msg);
    exit(1);
}

void handle_client(int client_sock) {
    char buffer[BUFFER_SIZE];
    int received, connection_sock;
    struct sockaddr_in server_addr;

    // Read the request from the client
    memset(buffer, 0, BUFFER_SIZE);
    received = read(client_sock, buffer, sizeof(buffer) - 1);
    if (received < 0) {
        error("Error reading from client");
    }
    buffer[received] = '\0';
    printf("Request Received:\n%s\n", buffer);

    // Extract the host and port from the request
    char method[10], host[256], path[256];
    int port = 80; // Default HTTP port
    sscanf(buffer, "%s http://%255[^:/]:%d/%255[^\n]", method, host, &port, path);
  
    // Create a socket to connect to the server
    connection_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (connection_sock < 0) {
        error("Error creating socket to server");
    }

    // Set up the server address struct
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    server_addr.sin_addr.s_addr = inet_addr(host);

    // Connect to the server
    if (connect(connection_sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        close(connection_sock);
        error("Connection failed to the server");
    }

    // Forward the request to the server
    write(connection_sock, buffer, received);
    memset(buffer, 0, BUFFER_SIZE);

    // Read the response from the server
    int total_received = 0;
    while ((received = read(connection_sock, buffer + total_received, BUFFER_SIZE - total_received - 1)) > 0) {
        total_received += received;
        buffer[total_received] = '\0';
    }
    if (received < 0) {
        close(connection_sock);
        error("Error reading from server");
    }

    // Send back the response to the client
    write(client_sock, buffer, total_received);
    printf("Response Sent Back:\n%s\n", buffer);

    // Cleanup
    close(connection_sock);
    close(client_sock);
}

int main() {
    int server_sock, client_sock;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);

    // Create a socket for the proxy server
    server_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sock < 0) {
        error("Error creating socket");
    }

    // Bind the socket to an address and port
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);
    if (bind(server_sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        close(server_sock);
        error("Error binding to port");
    }

    // Listen for incoming connections
    listen(server_sock, 5);
    printf("Proxy Server running on port %d...\n", PORT);

    // Accept and handle client connections in an infinite loop
    while (1) {
        client_sock = accept(server_sock, (struct sockaddr *)&client_addr, &client_len);
        if (client_sock < 0) {
            error("Error accepting client connection");
        }
        printf("Client connected!\n");
        handle_client(client_sock);
    }

    // Cleanup
    close(server_sock);
    return 0;
}