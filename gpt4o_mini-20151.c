//GPT-4o-mini DATASET v1.0 Category: Simple HTTP Proxy ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define BUFSIZE 4096
#define PORT 8888

void handle_client(int client_socket) {
    char buffer[BUFSIZE], method[BUFSIZE], url[BUFSIZE], path[BUFSIZE];
    int server_socket;
    struct sockaddr_in server;
    char *hostname;
    int port;
    int n;

    // Read the request from the client
    n = read(client_socket, buffer, sizeof(buffer) - 1);
    buffer[n] = '\0';

    // Parse the request line
    sscanf(buffer, "%s %s", method, url);
    if (strcasecmp(method, "GET") != 0) {
        printf("Only GET method is supported.\n");
        close(client_socket);
        return;
    }

    // Remove the "http://" prefix from the URL
    if (strncmp(url, "http://", 7) == 0) {
        hostname = url + 7; // skip "http://"
    } else {
        printf("Invalid URL format.\n");
        close(client_socket);
        return;
    }

    // Extract the hostname and path
    char *ptr = strchr(hostname, '/');
    if (ptr) {
        *ptr = '\0';
        strcpy(path, ptr + 1); // Path starts after '/'
    } else {
        strcpy(path, ""); // No path provided
    }
    port = 80; // Default HTTP port

    // Create socket to connect to the web server
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Error creating socket");
        close(client_socket);
        return;
    }

    // Set up the server address structure
    server.sin_family = AF_INET;
    server.sin_port = htons(port);
    server.sin_addr.s_addr = inet_addr(hostname); // Assuming the hostname resolves to an IP

    // Connect to the web server
    if (connect(server_socket, (struct sockaddr*)&server, sizeof(server)) < 0) {
        perror("Connection to the server failed");
        close(client_socket);
        close(server_socket);
        return;
    }

    // Forward the HTTP request to the server
    sprintf(buffer, "GET /%s HTTP/1.1\r\nHost: %s\r\nConnection: close\r\n\r\n", path, hostname);
    write(server_socket, buffer, strlen(buffer));

    // Read the response from the server and send it back to the client
    while ((n = read(server_socket, buffer, sizeof(buffer))) > 0) {
        write(client_socket, buffer, n);
    }

    // Clean up
    close(server_socket);
    close(client_socket);
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_len = sizeof(client_addr);

    // Create a socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Error creating socket");
        exit(1);
    }

    // Prepare the sockaddr_in structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket
    if (bind(server_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(server_socket);
        exit(1);
    }

    // Listen for incoming connections
    if (listen(server_socket, 10) < 0) {
        perror("Listen failed");
        close(server_socket);
        exit(1);
    }

    printf("HTTP proxy server is running on port %d\n", PORT);

    // Accept incoming connections in a loop
    while (1) {
        client_socket = accept(server_socket, (struct sockaddr*)&client_addr, &client_addr_len);
        if (client_socket < 0) {
            perror("Accept failed");
            continue;
        }

        // Handle the client request
        handle_client(client_socket);
    }

    close(server_socket);
    return 0;
}