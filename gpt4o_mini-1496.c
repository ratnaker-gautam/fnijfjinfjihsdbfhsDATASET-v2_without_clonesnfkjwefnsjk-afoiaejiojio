//GPT-4o-mini DATASET v1.0 Category: Simple Web Server ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void handle_client(int client_socket);
void send_response(int client_socket, const char *status, const char *content_type, const char *body);
void start_server();
void cleanup();

int main() {
    start_server();
    return 0;
}

void start_server() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_len = sizeof(client_addr);

    // Create socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Configure server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY; // Accept connections from any IP
    server_addr.sin_port = htons(PORT);

    // Bind the socket
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("Bind failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(server_socket, 5) == -1) {
        perror("Listen failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    printf("Server is running on http://localhost:%d\n", PORT);

    // Accept client connections in a loop
    while (1) {
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_addr_len);
        if (client_socket == -1) {
            perror("Client accept failed");
            continue; // Handle error but keep the server running
        }
        handle_client(client_socket);
        close(client_socket);
    }

    cleanup();
}

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    ssize_t bytes_read = read(client_socket, buffer, sizeof(buffer) - 1);
    
    if (bytes_read < 0) {
        perror("Read failed");
        return;
    }

    buffer[bytes_read] = '\0'; // Null-terminate the buffer
    printf("Received request:\n%s\n", buffer);

    // Check if it's a GET request
    if (strncmp(buffer, "GET", 3) == 0) {
        send_response(client_socket, "HTTP/1.1 200 OK", "text/html", "<html><body><h1>Hello, World!</h1></body></html>");
    } else {
        send_response(client_socket, "HTTP/1.1 501 Not Implemented", "text/plain", "Only GET method is supported");
    }
}

void send_response(int client_socket, const char *status, const char *content_type, const char *body) {
    char response[BUFFER_SIZE];

    // Format the HTTP response
    snprintf(response, sizeof(response),
             "%s\n"
             "Content-Type: %s\n"
             "Content-Length: %zu\n"
             "Connection: close\n\n"
             "%s",
             status, content_type, strlen(body), body);

    write(client_socket, response, strlen(response)); // Send the response
}

void cleanup() {
    // Placeholder for cleanup operations if needed
    // such as closing lingering resources or logging
}