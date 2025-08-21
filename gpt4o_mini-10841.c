//GPT-4o-mini DATASET v1.0 Category: Simple HTTP Proxy ; Style: single-threaded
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
    exit(EXIT_FAILURE);
}

// Function to handle client requests
void handle_client(int client_sock) {
    char buffer[BUFFER_SIZE];
    int bytes_read;

    // Read the request from the client
    bytes_read = read(client_sock, buffer, sizeof(buffer) - 1);
    if (bytes_read < 0) {
        error("Failed to read from client");
    }

    buffer[bytes_read] = '\0'; // Null-terminate the request

    printf("Client request:\n%s\n", buffer);

    // Find the target host and port from the request
    char host[256];
    int port = 80; // Default HTTP port
    sscanf(buffer, "GET http://%[^:/]:%d", host, &port);
    if (strlen(host) == 0) {
        sscanf(buffer, "GET http://%[^/]", host);
    }

    // Connect to the target server
    int server_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sock < 0) {
        error("Could not create socket for server");
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    if (inet_pton(AF_INET, host, &server_addr.sin_addr) <= 0) {
        error("Invalid address/ Address not supported");
    }

    if (connect(server_sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error("Connection to the server failed");
    }

    // Send the request to the server
    write(server_sock, buffer, bytes_read);

    // Read the response from the server
    while ((bytes_read = read(server_sock, buffer, sizeof(buffer))) > 0) {
        // Send the server's response back to the client
        write(client_sock, buffer, bytes_read);
    }

    if (bytes_read < 0) {
        error("Error reading from server");
    }

    // Clean up
    close(server_sock);
    close(client_sock);
}

// Main function to start the proxy server
int main() {
    int server_sock, client_sock;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_len = sizeof(client_addr);

    // Create the server socket
    server_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sock < 0) {
        error("Could not create socket");
    }

    // Set up the server address structure
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY; // Listen on all interfaces
    server_addr.sin_port = htons(PORT);

    // Bind the socket to the port
    if (bind(server_sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error("Bind failed");
    }

    // Start listening for incoming connections
    if (listen(server_sock, 5) < 0) {
        error("Listen failed");
    }

    printf("Proxy Server listening on port %d\n", PORT);

    while (1) {
        // Accept a client connection
        client_sock = accept(server_sock, (struct sockaddr *)&client_addr, &client_addr_len);
        if (client_sock < 0) {
            error("Accepted failed");
        }

        // Handle the client request
        handle_client(client_sock);
    }

    // Clean up
    close(server_sock);
    return 0;
}