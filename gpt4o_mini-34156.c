//GPT-4o-mini DATASET v1.0 Category: Simple HTTP Proxy ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>

#define PORT 8080
#define BUFFER_SIZE 4096

void error(const char *msg) {
    perror(msg);
    exit(1);
}

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    memset(buffer, 0, sizeof(buffer));

    // Read the request from the client
    int bytes_received = recv(client_socket, buffer, sizeof(buffer) - 1, 0);
    if (bytes_received < 0) {
        error("Failed to read from client.");
    }

    // Display the request in the console
    printf("Received request:\n%s\n", buffer);

    // Extract host and port (Assuming a standard HTTP format)
    char *host_start = strstr(buffer, "Host: ");
    if (host_start == NULL) {
        error("Failed to identify Host in request.");
    }
    host_start += 6; // Move the pointer to the end of "Host: "
    char *host_end = strstr(host_start, "\r\n");
    if (host_end == NULL) {
        error("Unable to find end of Host line.");
    }
    *host_end = '\0'; // Terminate the host string
    
    // Default port for HTTP
    int port = 80;
    char *colon = strchr(host_start, ':');
    if (colon != NULL) {
        *colon = '\0';
        port = atoi(colon + 1);
    }

    // Create socket to communicate with target server
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        error("Cannot create socket for server.");
    }

    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    server_addr.sin_addr.s_addr = inet_addr(host_start);

    // Connect to the server
    if (connect(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error("Connection to the server failed.");
    }

    // Forward the request to the server
    send(server_socket, buffer, bytes_received, 0);
    memset(buffer, 0, sizeof(buffer));

    // Receive the response from the server
    int bytes_received_from_server;
    while ((bytes_received_from_server = recv(server_socket, buffer, sizeof(buffer) - 1, 0)) > 0) {
        // Send the response back to the client
        send(client_socket, buffer, bytes_received_from_server, 0);
        memset(buffer, 0, sizeof(buffer));
    }

    // Clean up
    close(server_socket);
    close(client_socket);
}

int main() {
    int proxy_socket, client_socket;
    struct sockaddr_in proxy_addr, client_addr;
    socklen_t client_addr_len = sizeof(client_addr);

    // Create the proxy socket
    proxy_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (proxy_socket < 0) {
        error("Unable to create socket.");
    }

    // Set up the proxy address
    proxy_addr.sin_family = AF_INET;
    proxy_addr.sin_addr.s_addr = INADDR_ANY;
    proxy_addr.sin_port = htons(PORT);

    // Bind the socket
    if (bind(proxy_socket, (struct sockaddr *)&proxy_addr, sizeof(proxy_addr)) < 0) {
        error("Binding failed.");
    }

    // Listen for incoming connections
    listen(proxy_socket, 5);
    printf("Proxy server running on port %d...\n", PORT);

    while (1) {
        // Accept incoming client connections
        client_socket = accept(proxy_socket, (struct sockaddr *)&client_addr, &client_addr_len);
        if (client_socket < 0) {
            perror("Error accepting connection.");
            continue;
        }
        
        // Handle client request in a new function
        handle_client(client_socket);
    }

    // Close the proxy socket
    close(proxy_socket);
    return 0;
}