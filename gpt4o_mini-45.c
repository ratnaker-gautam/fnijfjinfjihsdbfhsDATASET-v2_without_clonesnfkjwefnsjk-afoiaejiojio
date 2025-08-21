//GPT-4o-mini DATASET v1.0 Category: Simple HTTP Proxy ; Style: invasive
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
    ssize_t bytes_read;

    // Read request from client
    bytes_read = read(client_socket, buffer, sizeof(buffer));
    if (bytes_read < 0) {
        perror("Failed to read from client");
        close(client_socket);
        return;
    }

    // We will find the HTTP request line
    char method[16], url[256], version[16];
    sscanf(buffer, "%s %s %s", method, url, version);
    
    // Determine the host
    char host[256];
    sscanf(strstr(url, "//") + 2, "%s", host);
    
    // Separate host and path
    char *path = strchr(host, '/');
    if (path) {
        *path++ = '\0'; // Null-terminate the host part and shift path
    } else {
        path = ""; // No path, serve root
    }

    // Create a socket for the remote server
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Socket creation failed");
        close(client_socket);
        return;
    }

    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(80);
    inet_pton(AF_INET, host, &server_addr.sin_addr);

    // Connect to the remote server
    if (connect(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection to remote server failed");
        close(server_socket);
        close(client_socket);
        return;
    }

    // Forward the request to the remote server
    if (send(server_socket, buffer, bytes_read, 0) < 0) {
        perror("Failed to send request to server");
        close(server_socket);
        close(client_socket);
        return;
    }

    // Read the response from the remote server
    while ((bytes_read = recv(server_socket, buffer, sizeof(buffer), 0)) > 0) {
        // Send the response back to the client
        send(client_socket, buffer, bytes_read, 0);
    }

    if (bytes_read < 0) {
        perror("Failed to receive response from server");
    }

    // Clean up sockets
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
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Bind to the specified port
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Binding failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(server_socket, 5) < 0) {
        perror("Listening failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    printf("Proxy server is listening on port %d\n", PORT);

    // Accept incoming clients in a loop
    while (1) {
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_addr_len);
        if (client_socket < 0) {
            perror("Failed to accept client connection");
            continue;
        }

        // Handle the client in a separate function
        handle_client(client_socket);
    }

    // Close the server socket
    close(server_socket);
    return 0;
}