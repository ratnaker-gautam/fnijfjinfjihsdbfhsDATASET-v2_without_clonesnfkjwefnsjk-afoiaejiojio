//GPT-4o-mini DATASET v1.0 Category: Simple HTTP Proxy ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8888
#define BUFFER_SIZE 8192

void error(const char *msg) {
    perror(msg);
    exit(1);
}

void handle_client(int client_sock) {
    char buffer[BUFFER_SIZE];
    memset(buffer, 0, BUFFER_SIZE);

    // Read the HTTP request from the client
    int bytes_received = read(client_sock, buffer, sizeof(buffer) - 1);
    if (bytes_received < 0) {
        error("Failed to read from client");
    }
    
    printf("Received Request:\n%s\n", buffer);

    // Extract the first line to determine the target host
    char method[10], url[255];
    sscanf(buffer, "%s %s", method, url);
    
    // Parse the target hostname and port from the URL
    char hostname[255];
    int port = 80;
    sscanf(url, "http://%[^:]:%d", hostname, &port);
    
    if (url[4] == '/') {
        sscanf(url, "http://%[^/]", hostname);
    }

    printf("Connecting to %s:%d\n", hostname, port);

    // Create a socket to the target host
    int server_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sock < 0) {
        error("Could not create socket");
    }

    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    server_addr.sin_addr.s_addr = inet_addr(hostname);

    // Connect to the target server
    if (connect(server_sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error("Could not connect to server");
    }

    // Forward the HTTP request to the target server
    write(server_sock, buffer, bytes_received);
    
    // Read the server's response
    while ((bytes_received = read(server_sock, buffer, sizeof(buffer) - 1)) > 0) {
        buffer[bytes_received] = '\0'; // Null-terminate the buffer
        printf("Forwarding Response:\n%s\n", buffer);
        write(client_sock, buffer, bytes_received); // Send response back to client
    }

    // Clean up
    close(server_sock);
    close(client_sock);
}

int main() {
    int sockfd, client_sock;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);

    // Create the socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        error("Could not create socket");
    }
    
    // Set up the server address structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket to the port
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error("Failed to bind socket");
    }

    // Listen for incoming connections
    listen(sockfd, 5);
    printf("Proxy server listening on port %d\n", PORT);

    // Main loop to handle incoming connections
    while (1) {
        // Accept a new incoming connection
        client_sock = accept(sockfd, (struct sockaddr *)&client_addr, &client_len);
        if (client_sock < 0) {
            error("Failed to accept connection");
        }

        // Handle the client in a separate function
        handle_client(client_sock);
    }

    close(sockfd);
    return 0;
}