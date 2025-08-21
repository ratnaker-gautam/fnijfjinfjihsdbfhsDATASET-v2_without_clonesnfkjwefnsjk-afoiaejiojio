//GPT-4o-mini DATASET v1.0 Category: Simple HTTP Proxy ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define BUFFER_SIZE 4096
#define PORT 8080

void error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

void handle_request(int client_sock) {
    char buffer[BUFFER_SIZE];
    memset(buffer, 0, BUFFER_SIZE);
    
    // Read the request from the client
    int received = read(client_sock, buffer, BUFFER_SIZE - 1);
    if (received < 0) {
        error("Error reading from socket");
    }

    // Extract the host and port from the request
    char method[10], url[100], http_version[10];
    sscanf(buffer, "%s %s %s", method, url, http_version);

    // Prepare to connect to the destination server
    char host[100];
    int port = 80;  // Default HTTP port

    // Find and extract the host from the URL
    if (strncmp(url, "http://", 7) == 0) {
        strcpy(host, url + 7);
        char *p = strchr(host, '/');
        if (p) {
            *p = 0;  // Null-terminate to get the host
        }
    } else {
        strcpy(host, url);
    }

    // Check for a port number in the host
    char *p = strchr(host, ':');
    if (p) {
        *p = 0;  // Null-terminate the host
        port = atoi(p + 1);
    }

    // Connect to the destination server
    int server_sock;
    struct sockaddr_in server_addr;

    server_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sock < 0) {
        error("Could not create socket");
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    
    if (inet_pton(AF_INET, host, &server_addr.sin_addr) <= 0) {
        error("Invalid address");
    }

    // Connect to server
    if (connect(server_sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error("Connection to server failed");
    }

    // Forward the client's request to the server
    write(server_sock, buffer, received);

    // Read the response from the server
    while ((received = read(server_sock, buffer, BUFFER_SIZE)) > 0) {
        // Send the response back to the client
        write(client_sock, buffer, received);
    }

    if (received < 0) {
        error("Error reading from server");
    }

    // Clean up
    close(server_sock);
    close(client_sock);
}

int main() {
    int proxy_sock;
    struct sockaddr_in proxy_addr;
    
    // Create socket
    proxy_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (proxy_sock < 0) {
        error("Could not create socket");
    }

    memset(&proxy_addr, 0, sizeof(proxy_addr));
    proxy_addr.sin_family = AF_INET;
    proxy_addr.sin_addr.s_addr = INADDR_ANY;  // Accept connections from any IP
    proxy_addr.sin_port = htons(PORT);

    // Bind socket
    if (bind(proxy_sock, (struct sockaddr *)&proxy_addr, sizeof(proxy_addr)) < 0) {
        error("Binding failed");
    }

    // Start listening
    if (listen(proxy_sock, 5) < 0) {
        error("Listen failed");
    }
    
    printf("Proxy server listening on port %d...\n", PORT);

    while (1) {
        // Accept incoming connections
        int client_sock = accept(proxy_sock, NULL, NULL);
        if (client_sock < 0) {
            error("Accept failed");
        }

        // Handle the request in a separate function
        handle_request(client_sock);
    }

    // Close the proxy socket (this code won't be reached in this example)
    close(proxy_sock);
    return 0;
}