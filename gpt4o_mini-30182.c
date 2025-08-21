//GPT-4o-mini DATASET v1.0 Category: Simple Web Server ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void respond(int client_socket) {
    char buffer[BUFFER_SIZE];
    char *http_response;
    int received = read(client_socket, buffer, sizeof(buffer) - 1);
    if (received < 0) {
        perror("Read failed");
        close(client_socket);
        return;
    }

    buffer[received] = '\0'; // Null terminate the buffer
    printf("Received request:\n%s\n", buffer);

    // Simple HTML response
    const char *http_response_template =
        "HTTP/1.1 200 OK\r\n"
        "Content-Type: text/html\r\n"
        "Connection: close\r\n"
        "\r\n"
        "<html>"
        "<head><title>Simple C Web Server</title></head>"
        "<body><h1>Hello, World!</h1>"
        "<p>This is a simple web server implemented in C.</p>"
        "<p>Request method used: <strong>%s</strong></p>"
        "</body>"
        "</html>";

    // Determine request method
    char request_method[8];
    sscanf(buffer, "%s", request_method);

    // Allocate response
    size_t response_size = strlen(http_response_template) + strlen(request_method) - 4; // for %s
    http_response = malloc(response_size);
    if (http_response == NULL) {
        perror("Memory allocation failed");
        close(client_socket);
        return;
    }

    snprintf(http_response, response_size, http_response_template, request_method);

    // Send response
    write(client_socket, http_response, response_size);
    free(http_response);
    close(client_socket);
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);

    // Create socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set up server address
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

    // Start listening for connections
    if (listen(server_socket, 5) < 0) {
        perror("Listen failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d...\n", PORT);

    // Main loop to accept connections
    while (1) {
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_len);
        if (client_socket < 0) {
            perror("Accept failed");
            close(server_socket);
            exit(EXIT_FAILURE);
        }

        printf("Accepted connection from client.\n");
        respond(client_socket); // Handle request
    }

    // Close server socket (this code will never be reached in the current infinite loop)
    close(server_socket);
    return 0;
}