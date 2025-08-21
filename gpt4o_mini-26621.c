//GPT-4o-mini DATASET v1.0 Category: Simple Web Server ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_BUFFER 1024

void respond(int client_socket, const char *status, const char *content_type, const char *body) {
    char response[MAX_BUFFER];
    int content_length = strlen(body);

    snprintf(response, sizeof(response),
             "HTTP/1.1 %s\r\n"
             "Content-Type: %s\r\n"
             "Content-Length: %d\r\n"
             "Connection: close\r\n"
             "\r\n"
             "%s",
             status, content_type, content_length, body);

    write(client_socket, response, strlen(response));
}

void handle_request(int client_socket) {
    char buffer[MAX_BUFFER];
    ssize_t bytes_read = read(client_socket, buffer, sizeof(buffer) - 1);
    if (bytes_read > 0) {
        buffer[bytes_read] = '\0'; // NULL terminate the received data
        
        // Simple GET request checking
        if (strstr(buffer, "GET ") == buffer) {
            if (strstr(buffer, "/") != NULL) {
                // Respond with a simple HTML page
                const char *html_body = "<html><body><h1>Welcome to My Simple Web Server!</h1></body></html>";
                respond(client_socket, "200 OK", "text/html", html_body);
            } else {
                // Respond with a 404 not found
                const char *html_body = "<html><body><h1>404 Not Found</h1></body></html>";
                respond(client_socket, "404 Not Found", "text/html", html_body);
            }
        } else {
            // Respond with a 400 bad request
            const char *html_body = "<html><body><h1>400 Bad Request</h1></body></html>";
            respond(client_socket, "400 Bad Request", "text/html", html_body);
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
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set up server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket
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

    printf("Server is running on port %d\n", PORT);

    // Main server loop
    while (1) {
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_addr_len);
        if (client_socket < 0) {
            perror("Accept failed");
            continue; // Continue to accept next connection
        }
        
        handle_request(client_socket);
    }

    // Close server socket
    close(server_socket);
    return 0;
}