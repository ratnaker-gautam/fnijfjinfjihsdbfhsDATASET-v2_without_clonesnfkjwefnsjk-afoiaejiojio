//GPT-4o-mini DATASET v1.0 Category: Simple Web Server ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void handle_client(int client_socket);
void send_response(int client_socket, const char *content, const char *content_type);

int main(void) {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len;

    // Create the socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Failed to create socket");
        return EXIT_FAILURE;
    }

    // Configure server address structure
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY; // Listen on all interfaces
    server_addr.sin_port = htons(PORT);

    // Bind the socket
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Binding failed");
        close(server_socket);
        return EXIT_FAILURE;
    }

    // Listen for incoming connections
    if (listen(server_socket, 5) < 0) {
        perror("Listen failed");
        close(server_socket);
        return EXIT_FAILURE;
    }
    
    printf("Simple Web Server running on http://localhost:%d/\n", PORT);

    // Server loop to accept client connections
    while (1) {
        client_len = sizeof(client_addr);
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_len);
        if (client_socket < 0) {
            perror("Accept failed");
            continue;
        }

        // Handle the client request in a separate function
        handle_client(client_socket);
    }

    close(server_socket);
    return EXIT_SUCCESS;
}

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    ssize_t bytes_read;

    // Read the request from the client
    bytes_read = read(client_socket, buffer, sizeof(buffer) - 1);
    if (bytes_read < 0) {
        perror("Failed to read request");
        close(client_socket);
        return;
    }

    // Null-terminate the buffer to treat it as a string
    buffer[bytes_read] = '\0';

    // Simple display of received request (for debugging)
    printf("Received request:\n%s\n", buffer);

    // Send a simple HTTP response
    const char *response_body = "<html><body><h1>Hello, World!</h1><p>Welcome to the simple web server.</p></body></html>";
    send_response(client_socket, response_body, "text/html");

    close(client_socket);
}

void send_response(int client_socket, const char *content, const char *content_type) {
    char response[BUFFER_SIZE];
    int content_length = strlen(content);

    // Create HTTP response
    snprintf(response, sizeof(response),
        "HTTP/1.1 200 OK\r\n"
        "Content-Type: %s\r\n"
        "Content-Length: %d\r\n"
        "Connection: close\r\n"
        "\r\n"
        "%s",
        content_type, content_length, content);

    // Send the response to the client
    write(client_socket, response, strlen(response));
}