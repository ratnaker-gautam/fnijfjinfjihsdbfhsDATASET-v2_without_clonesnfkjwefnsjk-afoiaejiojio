//GPT-4o-mini DATASET v1.0 Category: Simple HTTP Proxy ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 4096

void handle_client(int client_sock) {
    char buffer[BUFFER_SIZE];
    memset(buffer, 0, BUFFER_SIZE);

    // Read request from client
    int read_size = read(client_sock, buffer, BUFFER_SIZE - 1);
    if (read_size < 0) {
        perror("Read Error");
        close(client_sock);
        return;
    }

    // Parse the request line
    char method[10], url[256], version[10];
    sscanf(buffer, "%s %s %s", method, url, version);

    // Print request information
    printf("Request Method: %s\n", method);
    printf("Request URL: %s\n", url);
    printf("HTTP Version: %s\n", version);

    // Extract host and port (default to 80 if not specified)
    char host[256];
    int port = 80;
    sscanf(url, "http://%255[^:/]:%d", host, &port);
    char *p = strstr(url, "//");
    if (p) {
        p += 2;
        char *colon = strchr(p, ':');
        if (colon) {
            *colon = '\0';
            strcpy(host, p);
            port = atoi(colon + 1);
        } else {
            char *slash = strchr(p, '/');
            if (slash) {
                *slash = '\0';
                strcpy(host, p);
            } else {
                strcpy(host, p);
            }
        }
    }

    // Create socket to connect to the remote server
    int server_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sock < 0) {
        perror("Socket Creation Error");
        close(client_sock);
        return;
    }

    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    inet_pton(AF_INET, host, &server_addr.sin_addr);

    // Connect to the remote server
    if (connect(server_sock, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connect Error");
        close(server_sock);
        close(client_sock);
        return;
    }

    // Forward the client request to the server
    write(server_sock, buffer, read_size);

    // Read server response
    while ((read_size = read(server_sock, buffer, BUFFER_SIZE - 1)) > 0) {
        buffer[read_size] = '\0';
        // Send response back to client
        write(client_sock, buffer, read_size);
    }

    // Clean up
    close(server_sock);
    close(client_sock);
}

int main() {
    int proxy_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (proxy_sock < 0) {
        perror("Socket Creation Failed");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in proxy_addr;
    proxy_addr.sin_family = AF_INET;
    proxy_addr.sin_addr.s_addr = INADDR_ANY;
    proxy_addr.sin_port = htons(PORT);

    // Bind the socket
    if (bind(proxy_sock, (struct sockaddr*)&proxy_addr, sizeof(proxy_addr)) < 0) {
        perror("Bind Failed");
        close(proxy_sock);
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(proxy_sock, 10) < 0) {
        perror("Listen Failed");
        close(proxy_sock);
        exit(EXIT_FAILURE);
    }

    printf("Proxy Server Listening on Port: %d\n", PORT);

    // Main loop to accept clients
    while (1) {
        int client_sock = accept(proxy_sock, NULL, NULL);
        if (client_sock < 0) {
            perror("Accept Failed");
            continue;
        }

        // Handle client connection
        handle_client(client_sock);
    }

    // Clean up
    close(proxy_sock);
    return EXIT_SUCCESS;
}