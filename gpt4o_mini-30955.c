//GPT-4o-mini DATASET v1.0 Category: Simple HTTP Proxy ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <fcntl.h>
#include <errno.h>

#define PORT 8080
#define BUFFER_SIZE 8192

void handle_client(int client_sock) {
    char buffer[BUFFER_SIZE];
    int bytes_read;

    // Read request from client
    bytes_read = read(client_sock, buffer, sizeof(buffer) - 1);
    if (bytes_read <= 0) {
        perror("Failed to read from client");
        close(client_sock);
        return;
    }
    buffer[bytes_read] = '\0';

    // Parse the request
    char method[16], host[256], path[256];
    sscanf(buffer, "%15s http://%255[^/]/%255s", method, host, path);
    printf("Request method: %s, Host: %s, Path: %s\n", method, host, path);
    
    // Set up the server address struct
    struct sockaddr_in server_addr;
    int server_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sock < 0) {
        perror("Failed to create socket");
        close(client_sock);
        return;
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(80); // HTTP port
    server_addr.sin_addr.s_addr = inet_addr(host);

    // Connect to the target server
    if (connect(server_sock, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Failed to connect to server");
        close(server_sock);
        close(client_sock);
        return;
    }

    // Forward the request to the target server
    write(server_sock, buffer, bytes_read);

    // Read the response from the target server and send it to the client
    while ((bytes_read = read(server_sock, buffer, sizeof(buffer))) > 0) {
        write(client_sock, buffer, bytes_read);
    }

    // Clean up
    close(server_sock);
    close(client_sock);
}

int main() {
    int proxy_sock;
    struct sockaddr_in proxy_addr;

    // Create socket for incoming connections
    proxy_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (proxy_sock < 0) {
        perror("Failed to create socket");
        return 1;
    }

    // Set up the proxy address struct
    memset(&proxy_addr, 0, sizeof(proxy_addr));
    proxy_addr.sin_family = AF_INET;
    proxy_addr.sin_addr.s_addr = INADDR_ANY;
    proxy_addr.sin_port = htons(PORT);

    // Bind the socket
    if (bind(proxy_sock, (struct sockaddr*)&proxy_addr, sizeof(proxy_addr)) < 0) {
        perror("Bind failed");
        close(proxy_sock);
        return 1;
    }

    // Listen for incoming connections
    if (listen(proxy_sock, 10) < 0) {
        perror("Listen failed");
        close(proxy_sock);
        return 1;
    }

    printf("HTTP Proxy Server running on port %d\n", PORT);
    
    // Accept connections in a loop
    while (1) {
        int client_sock = accept(proxy_sock, NULL, NULL);
        if (client_sock < 0) {
            perror("Accept failed");
            continue;
        }

        // Handle the client connection
        if (fork() == 0) { // Child process
            close(proxy_sock); // Close the listening socket in the child
            handle_client(client_sock);
            exit(0); // Exit child process after handling
        }
        close(client_sock); // Parent closes the client socket
    }

    // Clean up
    close(proxy_sock);
    return 0;
}