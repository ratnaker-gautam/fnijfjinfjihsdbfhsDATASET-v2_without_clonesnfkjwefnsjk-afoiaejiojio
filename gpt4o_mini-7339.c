//GPT-4o-mini DATASET v1.0 Category: Simple HTTP Proxy ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define PORT 8080
#define BUFFER_SIZE 4096

void handle_client(int client_socket);
void forward_request(int client_socket, const char *request);
void send_response(int client_socket, const char *response, size_t response_length);
void parse_request(char *buffer, char *method, char *url);

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_len = sizeof(client_addr);

    // Create socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set up the server address structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    // Start listening for connections
    if (listen(server_socket, 5) < 0) {
        perror("Listen failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    printf("HTTP Proxy Server is running on port %d...\n", PORT);

    while (1) {
        // Accept a new connection
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_addr_len);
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
    read(client_socket, buffer, sizeof(buffer));

    char method[10], url[255];
    parse_request(buffer, method, url);

    printf("Request Method: %s, URL: %s\n", method, url);
    forward_request(client_socket, buffer);
}

void forward_request(int client_socket, const char *request) {
    char host[255];
    int port = 80;

    // Extract the host from the request
    sscanf(request, "GET http://%[^/:]:%d", host, &port);

    // Create a socket to connect to the actual server
    int server_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sock < 0) {
        perror("Failed to create socket for server");
        return;
    }

    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    server_addr.sin_addr.s_addr = inet_addr(host);

    // Connect to the server
    if (connect(server_sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection to the server failed");
        close(server_sock);
        return;
    }

    // Forward the request to the server
    write(server_sock, request, strlen(request));

    // Receive the response from the server
    char response[BUFFER_SIZE];
    size_t response_length = read(server_sock, response, sizeof(response) - 1);
    
    if (response_length > 0) {
        response[response_length] = '\0'; // Null-terminate the response
        send_response(client_socket, response, response_length);
    }

    close(server_sock);
}

void send_response(int client_socket, const char *response, size_t response_length) {
    // Send the response back to the client
    write(client_socket, response, response_length);
    printf("Response sent to the client.\n");
}

void parse_request(char *buffer, char *method, char *url) {
    // Simple request parsing for GET requests
    sscanf(buffer, "%s %s", method, url);
}