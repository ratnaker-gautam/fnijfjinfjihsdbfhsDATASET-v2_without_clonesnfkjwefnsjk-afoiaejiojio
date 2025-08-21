//GPT-4o-mini DATASET v1.0 Category: Simple Web Server ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <fcntl.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void handle_client(int client_socket);
void send_response(int client_socket, const char *status, const char *content_type, const char *body);
void serve_file(int client_socket, const char *file_path);

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_len = sizeof(client_addr);
    
    // Create socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Configure server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    // Start listening for incoming connections
    if (listen(server_socket, 5) < 0) {
        perror("listen failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    printf("Simple Web Server is running on port %d\n", PORT);

    // Accept incoming connections and handle clients
    while (1) {
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_addr_len);
        if (client_socket < 0) {
            perror("accept failed");
            continue;
        }

        handle_client(client_socket);
        close(client_socket);
    }

    // Close server socket (unreachable code)
    close(server_socket);
    return 0;
}

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    int bytes_received = read(client_socket, buffer, sizeof(buffer) - 1);
    if (bytes_received < 0) {
        perror("read failed");
        return;
    }

    buffer[bytes_received] = '\0'; // Null-terminate the buffer
    printf("Received request:\n%s\n", buffer);

    // Simple request parsing (only GET method supported here)
    if (strstr(buffer, "GET") == buffer) {
        char *file_path = strtok(buffer, " ");
        file_path = strtok(NULL, " ");
        
        // Normalize file path (only serving index.html and other static files)
        if (strcmp(file_path, "/") == 0) {
            file_path = "/index.html"; // Default file
        }

        // Serve requested file
        serve_file(client_socket, file_path);
    } else {
        // Respond with 400 Bad Request
        send_response(client_socket, "HTTP/1.1 400 Bad Request", "text/plain", "Unsupported request method.");
    }
}

void serve_file(int client_socket, const char *file_path) {
    char full_path[256];
    snprintf(full_path, sizeof(full_path), ".%s", file_path); // Serve file from current directory

    // Attempt to open the file
    int file = open(full_path, O_RDONLY);
    if (file < 0) {
        // File not found, respond with 404 Not Found
        send_response(client_socket, "HTTP/1.1 404 Not Found", "text/plain", "File not found.");
        return;
    }

    // Read the file content
    char file_buffer[BUFFER_SIZE];
    ssize_t bytes_read = read(file, file_buffer, sizeof(file_buffer) - 1);
    file_buffer[bytes_read] = '\0'; // Null-terminate the file content

    // Send the response header and file content
    send_response(client_socket, "HTTP/1.1 200 OK", "text/html", file_buffer);
    close(file);
}

void send_response(int client_socket, const char *status, const char *content_type, const char *body) {
    char response[BUFFER_SIZE];
    int body_length = strlen(body);
    snprintf(response, sizeof(response),
             "%s\r\n"
             "Content-Type: %s\r\n"
             "Content-Length: %d\r\n"
             "\r\n"
             "%s",
             status, content_type, body_length, body);

    // Send response to the client
    write(client_socket, response, strlen(response));
}