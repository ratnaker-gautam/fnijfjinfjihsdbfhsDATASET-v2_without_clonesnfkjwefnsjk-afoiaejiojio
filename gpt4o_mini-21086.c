//GPT-4o-mini DATASET v1.0 Category: Simple HTTP Proxy ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define PORT 8080
#define BUFFER_SIZE 4096

// Function to handle HTTP requests
void handle_request(int client_socket) {
    char buffer[BUFFER_SIZE];
    int bytes_read = read(client_socket, buffer, sizeof(buffer) - 1);
    
    if (bytes_read < 0) {
        perror("Failed to read request");
        close(client_socket);
        return;
    }
    buffer[bytes_read] = '\0';  // Null-terminate the request

    // Extract host and port from the request
    char method[10], host[100], path[200];
    int port = 80; // default port
    sscanf(buffer, "%s %s", method, path);
    char *host_start = strstr(buffer, "Host: ");
    if (host_start) {
        sscanf(host_start + 6, "%s", host);
        char *port_pos = strchr(host, ':');
        if (port_pos) {
            *port_pos = '\0'; // Terminate the hostname
            port = atoi(port_pos + 1);
        }
    }

    // Open a connection to the destination server
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    server_addr.sin_addr.s_addr = inet_addr(host);

    if (connect(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Failed to connect to server");
        close(client_socket);
        return;
    }

    // Forward the request to the destination server
    write(server_socket, buffer, bytes_read);

    // Read the response from the server
    while ((bytes_read = read(server_socket, buffer, sizeof(buffer))) > 0) {
        // Send the response back to the client
        write(client_socket, buffer, bytes_read);
    }

    // Clean up
    close(server_socket);
    close(client_socket);
}

// Function to start the proxy server
void start_proxy() {
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY; // Listen on all interfaces

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Failed to bind");
        exit(EXIT_FAILURE);
    }

    if (listen(server_socket, 10) < 0) {
        perror("Failed to listen");
        exit(EXIT_FAILURE);
    }

    printf("Proxy server is listening on port %d\n", PORT);

    while (1) {
        int client_socket = accept(server_socket, NULL, NULL);
        if (client_socket < 0) {
            perror("Failed to accept connection");
            continue; // Move on to the next request
        }
        handle_request(client_socket);
    }

    close(server_socket);
}

int main() {
    start_proxy();
    return 0; // This should never be reached
}