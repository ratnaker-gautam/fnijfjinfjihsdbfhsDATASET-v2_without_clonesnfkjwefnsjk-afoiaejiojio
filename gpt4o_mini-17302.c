//GPT-4o-mini DATASET v1.0 Category: Simple HTTP Proxy ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 4096
#define PORT 8080

void handle_client(int client_sock) {
    char buffer[BUFFER_SIZE];
    char method[10], url[100], protocol[10], host[100], *path;
    int server_sock;
    struct sockaddr_in server_addr;
    ssize_t bytes_read;

    // Read the request from the client
    bytes_read = read(client_sock, buffer, sizeof(buffer) - 1);
    if (bytes_read <= 0) {
        perror("Failed to read from client");
        close(client_sock);
        return;
    }
    buffer[bytes_read] = '\0';

    // Parse the request line (GET <url> HTTP/1.1)
    sscanf(buffer, "%s %s %s", method, url, protocol);
    path = strchr(url, '/') + 2;  // Skip protocol://
    sscanf(url, "http://%99[^/]", host);

    // Create socket to connect to target server
    server_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sock < 0) {
        perror("Failed to create socket");
        close(client_sock);
        return;
    }

    // Setup the server address structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(80);  // Default HTTP port
    server_addr.sin_addr.s_addr = inet_addr("93.184.216.34"); // Example target IP (www.example.com)

    // Connect to the target server
    if (connect(server_sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Failed to connect to server");
        close(server_sock);
        close(client_sock);
        return;
    }

    // Send the request to the server
    if (send(server_sock, buffer, bytes_read, 0) < 0) {
        perror("Failed to send request to server");
        close(server_sock);
        close(client_sock);
        return;
    }

    // Read the response from the server
    while ((bytes_read = recv(server_sock, buffer, sizeof(buffer) - 1, 0)) > 0) {
        buffer[bytes_read] = '\0';
        write(client_sock, buffer, bytes_read);  // Send response back to client
    }

    // Check for errors during receive
    if (bytes_read < 0) {
        perror("Failed to read from server");
    }

    // Cleanup
    close(server_sock);
    close(client_sock);
}

int main() {
    int server_sock, client_sock;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);

    // Create socket
    server_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sock < 0) {
        perror("Unable to create socket");
        exit(EXIT_FAILURE);
    }

    // Setup server address structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind socket to address
    if (bind(server_sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(server_sock);
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(server_sock, 5) < 0) {
        perror("Listen failed");
        close(server_sock);
        exit(EXIT_FAILURE);
    }
    printf("Proxy server listening on port %d...\n", PORT);

    // Main loop to handle incoming connections
    while (1) {
        client_sock = accept(server_sock, (struct sockaddr *)&client_addr, &addr_len);
        if (client_sock < 0) {
            perror("Accept failed");
            continue;
        }

        handle_client(client_sock);  // Handle the client in a separate function
    }

    // Cleanup
    close(server_sock);
    return 0;
}