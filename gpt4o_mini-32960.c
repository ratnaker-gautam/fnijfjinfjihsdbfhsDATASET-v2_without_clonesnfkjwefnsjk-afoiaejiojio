//GPT-4o-mini DATASET v1.0 Category: Simple HTTP Proxy ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <fcntl.h>

#define PORT 8080
#define BUFFER_SIZE 8192

void handle_client(int client_sock) {
    char buffer[BUFFER_SIZE], method[10], url[100], protocol[10];
    int bytes_received = read(client_sock, buffer, sizeof(buffer) - 1);
    if (bytes_received < 0) {
        perror("Failed to read from client");
        close(client_sock);
        return;
    }
    buffer[bytes_received] = '\0';

    // Extract the request line
    sscanf(buffer, "%s %s %s", method, url, protocol);
    printf("Method: %s, URL: %s, Protocol: %s\n", method, url, protocol);

    // Strip "http://" from the URL if present
    char *host = strstr(url, "://");
    if (host != NULL) {
        host += 3;
    } else {
        host = url;
    }
    char *path = strchr(host, '/');
    if (path) {
        *path = '\0';
        path++;
    } else {
        path = "";
    }

    // Create a socket to the server
    int server_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sock < 0) {
        perror("Unable to create socket");
        close(client_sock);
        return;
    }

    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(80);
    server_addr.sin_addr.s_addr = inet_addr(host);

    // Connect to the server
    if (connect(server_sock, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection to the server failed");
        close(server_sock);
        close(client_sock);
        return;
    }

    // Forward the request to the target server
    snprintf(buffer, sizeof(buffer), "%s /%s %s\r\nHost: %s\r\nConnection: close\r\n\r\n", method, path, protocol, host);
    write(server_sock, buffer, strlen(buffer));

    // Read the response from the server and send it to the client
    while ((bytes_received = read(server_sock, buffer, sizeof(buffer))) > 0) {
        write(client_sock, buffer, bytes_received);
    }

    // Clean up
    close(server_sock);
    close(client_sock);
}

int main() {
    int proxy_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (proxy_sock < 0) {
        perror("Cannot create socket");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in proxy_addr;
    proxy_addr.sin_family = AF_INET;
    proxy_addr.sin_port = htons(PORT);
    proxy_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(proxy_sock, (struct sockaddr*)&proxy_addr, sizeof(proxy_addr)) < 0) {
        perror("Bind failed");
        close(proxy_sock);
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(proxy_sock, 10) < 0) {
        perror("Listen failed");
        close(proxy_sock);
        exit(EXIT_FAILURE);
    }

    printf("Proxy server running on port %d...\n", PORT);
    while (1) {
        int client_sock = accept(proxy_sock, NULL, NULL);
        if (client_sock < 0) {
            perror("Accept failed");
            continue; // Continue accepting new clients
        }
        
        handle_client(client_sock);
    }

    // Clean up the proxy socket
    close(proxy_sock);
    return 0;
}