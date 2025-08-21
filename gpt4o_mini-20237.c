//GPT-4o-mini DATASET v1.0 Category: Simple HTTP Proxy ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define PORT 8080
#define BUFFER_SIZE 4096

void error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

void handle_client(int client_fd) {
    char buffer[BUFFER_SIZE];
    char method[10], url[256], protocol[10];

    // Read request
    int bytes_read = read(client_fd, buffer, sizeof(buffer) - 1);
    if (bytes_read < 0) {
        error("Reading from client failed");
    }
    
    buffer[bytes_read] = '\0';
    sscanf(buffer, "%s %s %s", method, url, protocol);

    // Extract hostname and port
    char hostname[256];
    int port = 80; // Default HTTP port
    char *start = strstr(url, "//");
    if (start) {
        start += 2; // Move past the "//"
        char *end = strchr(start, '/');
        if (end) *end = '\0'; // Null terminate hostname
        char *port_ptr = strchr(start, ':'); // Check for port number
        if (port_ptr) {
            *port_ptr = '\0'; // Null terminate hostname
            port = atoi(port_ptr + 1);
        }
        strcpy(hostname, start);
    } else {
        error("Invalid URL format");
    }

    // Create socket to the destination server
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        error("Failed to create socket for server");
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    if (inet_pton(AF_INET, hostname, &server_addr.sin_addr) <= 0) {
        error("Invalid address or address not supported");
    }

    // Connect to the server
    if (connect(server_fd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        error("Connection to server failed");
    }

    // Forward the request to the server
    write(server_fd, buffer, bytes_read);

    // Read the response from the server
    while ((bytes_read = read(server_fd, buffer, sizeof(buffer))) > 0) {
        // Send the response back to the client
        write(client_fd, buffer, bytes_read);
    }

    close(server_fd);
    close(client_fd);
}

int main() {
    int server_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sock < 0) {
        error("Could not create socket");
    }

    struct sockaddr_in server_addr, client_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind socket to the address and port
    if (bind(server_sock, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        error("Binding failed");
    }

    // Listen for incoming connections
    if (listen(server_sock, 5) < 0) {
        error("Listening failed");
    }

    printf("Proxy server listening on port %d\n", PORT);

    socklen_t client_len = sizeof(client_addr);
    while (1) {
        int client_fd = accept(server_sock, (struct sockaddr*)&client_addr, &client_len);
        if (client_fd < 0) {
            error("Accepting client connection failed");
        }

        handle_client(client_fd);
    }

    close(server_sock);
    return 0;
}