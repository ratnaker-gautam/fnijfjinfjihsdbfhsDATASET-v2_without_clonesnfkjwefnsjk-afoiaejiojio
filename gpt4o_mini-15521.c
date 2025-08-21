//GPT-4o-mini DATASET v1.0 Category: Simple HTTP Proxy ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <fcntl.h>
#include <errno.h>

#define PORT 8080
#define BUFFER_SIZE 4096

void error(const char *msg) {
    perror(msg);
    exit(1);
}

void handle_request(int client_sock) {
    char buffer[BUFFER_SIZE];
    memset(buffer, 0, BUFFER_SIZE);

    ssize_t received = recv(client_sock, buffer, sizeof(buffer) - 1, 0);
    if (received < 0) {
        error("Error receiving data");
    }

    // Simple HTTP request parsing
    char *http_method = strtok(buffer, " ");
    char *url = strtok(NULL, " ");
    if (!http_method || !url) {
        fprintf(stderr, "Invalid HTTP request\n");
        close(client_sock);
        return;
    }

    // Remove leading '/' to form host/path
    url++; // skip the leading '/'
    char *host_end = strchr(url, '/');
    if (host_end) {
        *host_end = '\0';
    } else {
        fprintf(stderr, "Invalid URL format\n");
        close(client_sock);
        return;
    }
    
    char *path = host_end ? host_end + 1 : "";
    
    // Create a connection to the actual server
    int server_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sock < 0) {
        error("Error creating socket");
    }

    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(80); // HTTP port
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1"); // Proxy to localhost for this example

    if (connect(server_sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error("Error connecting to server");
    }

    // Forward the request to the actual server
    sprintf(buffer, "%s /%s HTTP/1.1\r\nHost: %s\r\nConnection: close\r\n\r\n", http_method, path, url);
    send(server_sock, buffer, strlen(buffer), 0);

    // Read the server's response and forward it back to the client
    while ((received = recv(server_sock, buffer, sizeof(buffer), 0)) > 0) {
        send(client_sock, buffer, received, 0);
    }

    if (received < 0) {
        error("Error receiving response from server");
    }

    close(server_sock);
    close(client_sock);
}

int main() {
    int server_sock, client_sock;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);

    server_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sock < 0) {
        error("Error creating socket");
    }

    // Prepare the sockaddr_in structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY; // Accept from any IP
    server_addr.sin_port = htons(PORT); // Proxy port

    // Bind the socket
    if (bind(server_sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error("Error on binding");
    }

    // Start listening for incoming connections
    listen(server_sock, 5);
    printf("Proxy server listening on port %d\n", PORT);

    while (1) {
        client_sock = accept(server_sock, (struct sockaddr *)&client_addr, &client_len);
        if (client_sock < 0) {
            error("Error accepting connection");
        }
        printf("Accepted connection from client\n");

        // Handle client request
        handle_request(client_sock);
    }

    close(server_sock);
    return 0;
}