//GPT-4o-mini DATASET v1.0 Category: Simple HTTP Proxy ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <fcntl.h>
#include <errno.h>

#define BUFFER_SIZE 8192
#define PORT 8080

void error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

void handle_client(int client_sock) {
    char buffer[BUFFER_SIZE];
    memset(buffer, 0, BUFFER_SIZE);

    // Read the request from the client
    int received = read(client_sock, buffer, sizeof(buffer));
    if (received < 0) {
        error("Failed to read from client");
    }

    // Extract the host
    char *host_start = strstr(buffer, "Host: ");
    if (!host_start) {
        fprintf(stderr, "No Host header found\n");
        close(client_sock);
        return;
    }
    host_start += 6; // Skip "Host: "
    char *host_end = strstr(host_start, "\r\n");
    if (!host_end) {
        fprintf(stderr, "Malformed Host header\n");
        close(client_sock);
        return;
    }
    *host_end = '\0'; // Null terminate the host string
    printf("Host: %s\n", host_start);

    // Setting up server information
    int server_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sock < 0) {
        error("Could not create socket");
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(80); // Default HTTP port
    inet_pton(AF_INET, host_start, &server_addr.sin_addr);

    // Connect to the target server
    if (connect(server_sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error("Connection to server failed");
    }

    // Send the request to the target server
    send(server_sock, buffer, received, 0);

    // Clear the buffer for server's response
    memset(buffer, 0, BUFFER_SIZE);
    
    // Read response from server and send it back to client
    int bytes;
    while ((bytes = read(server_sock, buffer, sizeof(buffer))) > 0) {
        // Send the response back to the client
        send(client_sock, buffer, bytes, 0);
        memset(buffer, 0, BUFFER_SIZE);
    }

    if (bytes < 0) {
        error("Error reading from server");
    }

    // Cleanup
    close(server_sock);
    close(client_sock);
}

int main() {
    int proxy_sock, client_sock;
    struct sockaddr_in proxy_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);

    // Create listening socket
    proxy_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (proxy_sock < 0) {
        error("Could not create socket");
    }

    // Set up the proxy address structure
    memset(&proxy_addr, 0, sizeof(proxy_addr));
    proxy_addr.sin_family = AF_INET;
    proxy_addr.sin_addr.s_addr = INADDR_ANY;
    proxy_addr.sin_port = htons(PORT);

    // Bind the socket
    if (bind(proxy_sock, (struct sockaddr *)&proxy_addr, sizeof(proxy_addr)) < 0) {
        error("Failed to bind");
    }

    // Listen for incoming connections
    listen(proxy_sock, 10);
    printf("Proxy server running on port %d\n", PORT);

    while (1) {
        // Accept a client connection
        client_sock = accept(proxy_sock, (struct sockaddr *)&client_addr, &client_len);
        if (client_sock < 0) {
            error("Failed to accept client connection");
        }
        printf("Accepted connection from client\n");

        // Handle the client in a new function
        handle_client(client_sock);
    }

    // Cleanup - in practical applications, this point is never reached
    close(proxy_sock);
    return 0;
}