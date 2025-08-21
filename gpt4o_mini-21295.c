//GPT-4o-mini DATASET v1.0 Category: Simple HTTP Proxy ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <fcntl.h>

#define PORT 8080
#define BUFFER_SIZE 4096

void handle_client(int client_sock) {
    char buffer[BUFFER_SIZE];
    ssize_t bytes_read, bytes_written;

    // Read the request from the client
    bytes_read = read(client_sock, buffer, sizeof(buffer) - 1);
    if (bytes_read < 0) {
        perror("Read error");
        close(client_sock);
        return;
    }
    buffer[bytes_read] = '\0';

    // Extract the target server details from the request
    char method[5], host[100], path[200];
    sscanf(buffer, "%s http://%99[^/]%199s", method, host, path);

    // Print the request for debug
    printf("Request Method: %s, Host: %s, Path: %s\n", method, host, path);

    // Create a socket to connect to the target server
    int server_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sock < 0) {
        perror("Could not create server socket");
        close(client_sock);
        return;
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(80);
    inet_pton(AF_INET, host, &server_addr.sin_addr);

    // Connect to the target server
    if (connect(server_sock, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connect to server failed");
        close(server_sock);
        close(client_sock);
        return;
    }

    // Write the request to target server
    bytes_written = write(server_sock, buffer, bytes_read);
    if (bytes_written < 0) {
        perror("Write to server error");
    } else {
        printf("Forwarded %ld bytes to %s\n", bytes_written, host);
    }

    // Read the response from the server and send it to the client
    while ((bytes_read = read(server_sock, buffer, sizeof(buffer) - 1)) > 0) {
        buffer[bytes_read] = '\0';
        write(client_sock, buffer, bytes_read);
    }

    // Close the connections
    close(server_sock);
    close(client_sock);
}

int main() {
    int proxy_sock, client_sock;
    struct sockaddr_in proxy_addr, client_addr;
    socklen_t client_addr_len = sizeof(client_addr);

    // Create a socket for the proxy
    proxy_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (proxy_sock < 0) {
        perror("Could not create proxy socket");
        exit(EXIT_FAILURE);
    }

    // Setup the proxy address structure
    memset(&proxy_addr, 0, sizeof(proxy_addr));
    proxy_addr.sin_family = AF_INET;
    proxy_addr.sin_addr.s_addr = INADDR_ANY;
    proxy_addr.sin_port = htons(PORT);

    // Bind the socket to the port
    if (bind(proxy_sock, (struct sockaddr*)&proxy_addr, sizeof(proxy_addr)) < 0) {
        perror("Bind failed");
        close(proxy_sock);
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(proxy_sock, 5) < 0) {
        perror("Listen failed");
        close(proxy_sock);
        exit(EXIT_FAILURE);
    }

    printf("Simple HTTP Proxy running on port %d\n", PORT);

    // Main loop to accept connections
    while (1) {
        client_sock = accept(proxy_sock, (struct sockaddr*)&client_addr, &client_addr_len);
        if (client_sock < 0) {
            perror("Accept failed");
            continue;
        }

        // Handle the client in a new function
        handle_client(client_sock);
    }

    // Close the proxy socket (this line will never be reached)
    close(proxy_sock);
    return 0;
}