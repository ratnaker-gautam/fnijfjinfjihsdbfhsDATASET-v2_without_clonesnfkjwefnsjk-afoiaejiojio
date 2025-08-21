//GPT-4o-mini DATASET v1.0 Category: Simple HTTP Proxy ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define PORT 8888
#define BUFFER_SIZE 8192

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    memset(buffer, 0, BUFFER_SIZE);
    
    // Read HTTP request from client
    int read_size = read(client_socket, buffer, BUFFER_SIZE);
    if (read_size <= 0) {
        perror("Failed to read request");
        close(client_socket);
        return;
    }

    // Parse the request to find the target server
    char method[16], url[256], protocol[16];
    sscanf(buffer, "%15s %255s %15s", method, url, protocol);
  
    // Find the hostname and port from the URL
    char host[256];
    int port = 80; // Default HTTP port
    char *host_start = strstr(url, "://");
    if (host_start) {
        host_start += 3; // Skip "://"
    } else {
        host_start = url;
    }
    char *host_end = strchr(host_start, '/');
    if (host_end) {
        strncpy(host, host_start, host_end - host_start);
        host[host_end - host_start] = '\0';
    } else {
        strcpy(host, host_start);
    }

    char *port_ptr = strchr(host, ':');
    if (port_ptr) {
        *port_ptr = '\0';
        port = atoi(port_ptr + 1);
    }

    // Establish a connection to the target server
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Socket creation failed");
        close(client_socket);
        return;
    }

    struct sockaddr_in server_address;
    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(port);
    if (inet_pton(AF_INET, host, &server_address.sin_addr) <= 0) {
        perror("Invalid address");
        close(server_socket);
        close(client_socket);
        return;
    }

    // Connect to the server
    if (connect(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
        perror("Connection to server failed");
        close(server_socket);
        close(client_socket);
        return;
    }

    // Forward the client's request to the target server
    write(server_socket, buffer, read_size);

    // Read the response from the target server
    while ((read_size = read(server_socket, buffer, BUFFER_SIZE)) > 0) {
        // Send the response back to the client
        write(client_socket, buffer, read_size);
    }

    // Cleanup
    close(server_socket);
    close(client_socket);
}

int main() {
    int proxy_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (proxy_socket < 0) {
        perror("Socket creation failed");
        return EXIT_FAILURE;
    }

    struct sockaddr_in proxy_address;
    memset(&proxy_address, 0, sizeof(proxy_address));
    proxy_address.sin_family = AF_INET;
    proxy_address.sin_addr.s_addr = INADDR_ANY; // Bind to all interfaces
    proxy_address.sin_port = htons(PORT);

    if (bind(proxy_socket, (struct sockaddr *)&proxy_address, sizeof(proxy_address)) < 0) {
        perror("Bind failed");
        close(proxy_socket);
        return EXIT_FAILURE;
    }

    if (listen(proxy_socket, 10) < 0) {
        perror("Listen failed");
        close(proxy_socket);
        return EXIT_FAILURE;
    }

    printf("Proxy server listening on port %d...\n", PORT);

    while (1) {
        int client_socket = accept(proxy_socket, NULL, NULL);
        if (client_socket < 0) {
            perror("Accept failed");
            continue;
        }

        handle_client(client_socket);
    }

    close(proxy_socket);
    return EXIT_SUCCESS;
}