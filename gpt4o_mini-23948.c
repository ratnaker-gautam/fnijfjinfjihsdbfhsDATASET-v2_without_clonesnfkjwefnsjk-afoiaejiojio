//GPT-4o-mini DATASET v1.0 Category: Simple Web Server ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define SERVER_STRING "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n"
#define BUFFER_SIZE 1024

void handle_client(int client_socket);
void send_response(int client_socket, const char *response);
void serve_home(int client_socket);
void serve_not_found(int client_socket);

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_len = sizeof(client_addr);

    // Create socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set server address properties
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

    printf("Server listening on port %d...\n", PORT);

    // Main server loop
    while (1) {
        // Accept a new connection
        if ((client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_addr_len)) < 0) {
            perror("Accept failed");
            continue;
        }

        // Handle the client request
        handle_client(client_socket);
        close(client_socket);
    }

    // Close server socket (unreachable code in this scenario)
    close(server_socket);
    return 0;
}

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    ssize_t bytes_read;

    // Clear the buffer
    memset(buffer, 0, sizeof(buffer));

    // Read the request from the client
    bytes_read = read(client_socket, buffer, sizeof(buffer) - 1);

    if (bytes_read > 0) {
        // Log the request for debugging
        printf("Received request:\n%s\n", buffer);

        // Simple request handling
        if (strncmp(buffer, "GET / HTTP/1.1", 15) == 0) {
            serve_home(client_socket);
        } else {
            serve_not_found(client_socket);
        }
    } else {
        perror("Error reading from socket");
    }
}

void serve_home(int client_socket) {
    const char *html_response = SERVER_STRING
        "<html><head><title>My Simple Web Server</title></head>\n"
        "<body><h1>Welcome to My Simple Web Server!</h1>\n"
        "<p>This is a simple web server created in C.</p>\n"
        "<p><a href=\"/about\">About</a></p>"
        "</body></html>";

    send_response(client_socket, html_response);
}

void serve_not_found(int client_socket) {
    const char *not_found_response = 
        "HTTP/1.1 404 Not Found\r\n"
        "Content-Type: text/html\r\n\r\n"
        "<html><head><title>404 Not Found</title></head>\n"
        "<body><h1>404 Not Found</h1>\n"
        "<p>The page you are looking for does not exist.</p>\n"
        "</body></html>";

    send_response(client_socket, not_found_response);
}

void send_response(int client_socket, const char *response) {
    // Send the HTTP response to the client
    write(client_socket, response, strlen(response));
}