//GPT-4o-mini DATASET v1.0 Category: Simple HTTP Proxy ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define PORT 8888
#define BUFFER_SIZE 4096

// Function to handle client requests
void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    memset(buffer, 0, BUFFER_SIZE);
    
    // Read the client's request
    ssize_t bytes_received = recv(client_socket, buffer, BUFFER_SIZE - 1, 0);
    if (bytes_received <= 0) {
        perror("Failed to receive data");
        close(client_socket);
        return;
    }

    // Gratefully print the received request
    printf("Received request:\n%s\n", buffer);
    
    // Extract host and port from the client's request
    char host[256];
    int port = 80;
    
    // A simple way to parse the Host header for the target server
    char *host_ptr = strstr(buffer, "Host: ");
    if (host_ptr) {
        sscanf(host_ptr, "Host: %255s", host);
        char *port_ptr = strchr(host, ':');
        if (port_ptr) {
            port = atoi(port_ptr + 1);
            *port_ptr = '\0'; // Remove port part from host
        }
    } else {
        fprintf(stderr, "No Host found in request\n");
        close(client_socket);
        return;
    }

    // Create a socket to connect to the target server
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Failed to create socket");
        close(client_socket);
        return;
    }

    // Setup the server address structure
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    inet_pton(AF_INET, host, &server_addr.sin_addr);

    // Connect to the target server
    if (connect(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection to server failed");
        close(server_socket);
        close(client_socket);
        return;
    }

    // Gratefully send the received request to the target server
    send(server_socket, buffer, bytes_received, 0);
    
    // Process the response from the server
    while ((bytes_received = recv(server_socket, buffer, BUFFER_SIZE - 1, 0)) > 0) {
        // Send the data back to the client
        send(client_socket, buffer, bytes_received, 0);
    }

    // Close the connections
    close(server_socket);
    close(client_socket);
    printf("Connection closed with %s\n", host);
}

int main() {
    // Gratefully inform the user about starting the proxy server
    printf("Starting simple HTTP Proxy Server on port %d\n", PORT);

    // Create a socket for the proxy server
    int proxy_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (proxy_socket < 0) {
        perror("Failed to create proxy socket");
        return EXIT_FAILURE;
    }

    // Setup address structure for the proxy server
    struct sockaddr_in proxy_addr;
    proxy_addr.sin_family = AF_INET;
    proxy_addr.sin_addr.s_addr = INADDR_ANY;
    proxy_addr.sin_port = htons(PORT);

    // Bind the socket to the specified port
    if (bind(proxy_socket, (struct sockaddr *)&proxy_addr, sizeof(proxy_addr)) < 0) {
        perror("Binding failed");
        close(proxy_socket);
        return EXIT_FAILURE;
    }

    // Listen for incoming connections
    if (listen(proxy_socket, 5) < 0) {
        perror("Listening failed");
        close(proxy_socket);
        return EXIT_FAILURE;
    }

    printf("Proxy server is ready to receive connections...\n");

    while (1) {
        struct sockaddr_in client_addr;
        socklen_t client_len = sizeof(client_addr);

        // Accept a new client connection
        int client_socket = accept(proxy_socket, (struct sockaddr *)&client_addr, &client_len);
        if (client_socket < 0) {
            perror("Failed to accept connection");
            continue; // Gratefully handle the next connection if there's an error
        }

        // Gratefully handle the client in a new function
        handle_client(client_socket);
    }

    // Close the proxy socket (unreachable code, but good practice)
    close(proxy_socket);
    return EXIT_SUCCESS;
}