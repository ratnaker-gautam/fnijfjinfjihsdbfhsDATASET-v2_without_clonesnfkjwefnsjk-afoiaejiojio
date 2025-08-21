//GPT-4o-mini DATASET v1.0 Category: Simple Web Server ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define RESPONSE_TEMPLATE "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\nContent-Length: %lu\r\n\r\n%s"

void serve_file(int client_socket, const char *file_path) {
    FILE *file = fopen(file_path, "r");
    if (!file) {
        const char *not_found = "HTTP/1.1 404 Not Found\r\nContent-Type: text/html\r\n\r\n<h1>404 Not Found</h1>";
        send(client_socket, not_found, strlen(not_found), 0);
        return;
    }

    // Read file content into buffer
    char *content = NULL;
    long length;
    fseek(file, 0, SEEK_END);
    length = ftell(file);
    fseek(file, 0, SEEK_SET);
    
    content = malloc(length);
    fread(content, 1, length, file);
    fclose(file);

    // Create HTTP response
    char response[BUFFER_SIZE];
    snprintf(response, sizeof(response), RESPONSE_TEMPLATE, length, content);
    send(client_socket, response, strlen(response), 0);
    free(content);
}

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    ssize_t bytes_read = read(client_socket, buffer, sizeof(buffer) - 1);
    buffer[bytes_read] = '\0';  // Null terminate the buffer

    // Simple request parser (only GET requests)
    if (strncmp(buffer, "GET ", 4) == 0) {
        char *file_path_start = buffer + 4;
        char *file_path_end = strchr(file_path_start, ' ');
        if (file_path_end) {
            *file_path_end = '\0';  // Null terminate the requested path
            char file_path[BUFFER_SIZE];
            snprintf(file_path, sizeof(file_path), ".%s", file_path_start);

            // Serve the requested file
            serve_file(client_socket, file_path);
        }
    }

    close(client_socket);
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_len = sizeof(client_addr);

    // Create socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Failed to create socket");
        return EXIT_FAILURE;
    }

    // Configure server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind socket
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Binding failed");
        close(server_socket);
        return EXIT_FAILURE;
    }

    // Listen for incoming connections
    if (listen(server_socket, 5) < 0) {
        perror("Listening failed");
        close(server_socket);
        return EXIT_FAILURE;
    }

    printf("Simple Web Server started at http://localhost:%d\n", PORT);

    // Server loop
    while (1) {
        // Accept client connection
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_addr_len);
        if (client_socket < 0) {
            perror("Accepting connection failed");
            continue;
        }

        // Handle the client request
        handle_client(client_socket);
    }

    // Close server socket (unreachable in this simple loop)
    close(server_socket);
    return EXIT_SUCCESS;
}