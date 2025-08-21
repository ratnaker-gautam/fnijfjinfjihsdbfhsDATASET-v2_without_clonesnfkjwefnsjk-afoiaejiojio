//GPT-4o-mini DATASET v1.0 Category: Simple Web Server ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <fcntl.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void handle_client(int client_socket);
void send_response(int client_socket, const char *response_body, const char *content_type);
void send_file(int client_socket, const char *file_path);
void not_found(int client_socket);

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_address, client_address;
    socklen_t client_len = sizeof(client_address);

    // Create socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Failed to create socket");
        return EXIT_FAILURE;
    }

    // Set up server address struct
    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(PORT);

    // Bind socket
    if (bind(server_socket, (struct sockaddr *) &server_address, sizeof(server_address)) < 0) {
        perror("Bind failed");
        close(server_socket);
        return EXIT_FAILURE;
    }

    // Start listening
    if (listen(server_socket, 5) < 0) {
        perror("Listen failed");
        close(server_socket);
        return EXIT_FAILURE;
    }
    
    printf("Server is listening on port %d\n", PORT);

    // Main loop to accept and handle clients
    while (1) {
        client_socket = accept(server_socket, (struct sockaddr *) &client_address, &client_len);
        if (client_socket < 0) {
            perror("Accept failed");
            continue;
        }

        printf("Accepted connection\n");
        handle_client(client_socket);
        close(client_socket);
    }

    close(server_socket);
    return EXIT_SUCCESS;
}

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    int bytes_read = read(client_socket, buffer, BUFFER_SIZE - 1);
    if (bytes_read < 0) {
        perror("Failed to read request");
        return;
    }
    buffer[bytes_read] = '\0';

    // Basic request parsing
    char method[8], path[100];
    sscanf(buffer, "%s %s", method, path);

    // Only handle GET requests
    if (strcasecmp(method, "GET") == 0) {
        // Remove leading '/' from URL
        char *file_path = (strcmp(path, "/") == 0) ? "index.html" : path + 1;
        send_file(client_socket, file_path);
    } else {
        not_found(client_socket);
    }
}

void send_response(int client_socket, const char *response_body, const char *content_type) {
    char response[BUFFER_SIZE];
    snprintf(response, sizeof(response), "HTTP/1.1 200 OK\nContent-Type: %s\nContent-Length: %lu\n\n%s", 
             content_type, strlen(response_body), response_body);
    write(client_socket, response, strlen(response));
}

void send_file(int client_socket, const char *file_path) {
    int file = open(file_path, O_RDONLY);
    if (file < 0) {
        not_found(client_socket);
        return;
    }

    char response_body[BUFFER_SIZE];
    int bytes_read = read(file, response_body, sizeof(response_body) - 1);
    close(file);
    response_body[bytes_read] = '\0';

    const char *content_type = "text/html";
    send_response(client_socket, response_body, content_type);
}

void not_found(int client_socket) {
    const char *response_body = "<h1>404 Not Found</h1>";
    send_response(client_socket, response_body, "text/html");
}