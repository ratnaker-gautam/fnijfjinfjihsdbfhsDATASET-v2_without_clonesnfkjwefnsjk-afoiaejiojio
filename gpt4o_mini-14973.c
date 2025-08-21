//GPT-4o-mini DATASET v1.0 Category: Simple Web Server ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_CLIENTS 5
#define BUFFER_SIZE 1024

void handle_client(int client_socket);
void send_response(int client_socket, const char *content_type, const char *body);
void error(const char *msg);

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);

    // Create socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        error("Error opening socket");
    }

    // Set up the server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error("Error on binding");
    }

    // Listen for incoming connections
    listen(server_socket, MAX_CLIENTS);
    printf("Server is listening on port %d...\n", PORT);

    while (1) {
        // Accept a new client connection
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_len);
        if (client_socket < 0) {
            error("Error on accept");
        }

        // Handle the client
        handle_client(client_socket);
        
        // Close the client socket
        close(client_socket);
    }

    // Close the server socket (this line will never be reached)
    close(server_socket);
    return 0;
}

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    memset(buffer, 0, BUFFER_SIZE);

    // Read the request from the client
    read(client_socket, buffer, BUFFER_SIZE - 1);
    printf("Received request:\n%s\n", buffer);

    // Check if the request is valid (simple GET request check)
    if (strstr(buffer, "GET / HTTP/1.1") != NULL) {
        const char *response_body = "<html><body><h1>Hello, World!</h1></body></html>";
        send_response(client_socket, "text/html", response_body);
    } else {
        const char *response_body = "<html><body><h1>404 Not Found</h1></body></html>";
        send_response(client_socket, "text/html", response_body);
    }
}

void send_response(int client_socket, const char *content_type, const char *body) {
    char response[BUFFER_SIZE];
    int body_length = strlen(body);

    // Create the HTTP response
    snprintf(response, sizeof(response), "HTTP/1.1 200 OK\r\n"
                                         "Content-Type: %s\r\n"
                                         "Content-Length: %d\r\n"
                                         "\r\n"
                                         "%s", content_type, body_length, body);

    write(client_socket, response, strlen(response));
}

void error(const char *msg) {
    perror(msg);
    exit(1);
}