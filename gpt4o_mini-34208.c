//GPT-4o-mini DATASET v1.0 Category: Simple HTTP Proxy ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define PORT 8080
#define BUFFER_SIZE 4096

void handle_client(int client_socket);
void forward_request(int client_socket, char *request);
void send_response(int client_socket, const char *response, int response_size);

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);

    // Create socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Prepare server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind socket
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(server_socket, 10) < 0) {
        perror("Listen failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    printf("Proxy server listening on port %d...\n", PORT);

    while (1) {
        // Accept incoming connections
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addr_len);
        if (client_socket < 0) {
            perror("Accept failed");
            continue;
        }

        printf("Accepted a connection...\n");
        handle_client(client_socket);
        close(client_socket);
    }

    close(server_socket);
    return 0;
}

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    int bytes_read;

    // Read HTTP request from client
    bytes_read = read(client_socket, buffer, BUFFER_SIZE - 1);
    if (bytes_read < 0) {
        perror("Read failed");
        return;
    }

    buffer[bytes_read] = '\0';
    printf("Received request:\n%s\n", buffer);

    // Forward the request to the target server
    forward_request(client_socket, buffer);
}

void forward_request(int client_socket, char *request) {
    char *host = NULL;
    char *port_str = NULL;
    char upstream_buffer[BUFFER_SIZE];
    char response_buffer[BUFFER_SIZE];
    
    // Extract the host and port from the request
    sscanf(request, "GET http://%m[^/:]:%m[0-9] ", &host, &port_str);
    char *host_port = host ? host : "localhost";

    printf("Forwarding request to %s...\n", host_port);
    
    // Create the socket to the remote server
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Socket creation for upstream failed");
        return;
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(!port_str ? 80 : atoi(port_str));
    server_addr.sin_addr.s_addr = inet_addr(host_port);

    // Connect to the target server
    if (connect(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection to upstream server failed");
        close(server_socket);
        return;
    }

    // Send the request to the target server
    send(server_socket, request, strlen(request), 0);

    // Read the response from the target server
    int response_length;
    response_length = recv(server_socket, response_buffer, BUFFER_SIZE - 1, 0);
    if (response_length < 0) {
        perror("Response receive failed");
        close(server_socket);
        return;
    }

    response_buffer[response_length] = '\0';
    printf("Received response from server:\n%s\n", response_buffer);

    // Send the response back to the client
    send_response(client_socket, response_buffer, response_length);

    close(server_socket);
    free(host);
    free(port_str);
}

void send_response(int client_socket, const char *response, int response_size) {
    // Send the response size to client
    send(client_socket, response, response_size, 0);
    printf("Response sent back to client.\n");
}