//GPT-4o-mini DATASET v1.0 Category: Simple Web Server ; Style: ephemeral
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
#define HTML_FILE "index.html"

void handle_request(int client_socket);
void send_response(int client_socket, const char *status, const char *content_type, const char *body);

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);

    // Create socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Failed to create socket");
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

    // Listen for incoming connections
    if (listen(server_socket, 1) < 0) {
        perror("Listen failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    printf("Server is running on port %d...\n", PORT);

    while (1) {
        // Accept a new client connection
        if ((client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addr_len)) < 0) {
            perror("Accept failed");
            continue; // Loop back on error
        }

        // Fork a new process to handle the client
        if (fork() == 0) {
            // In the child process
            close(server_socket); // Close the server socket in child
            handle_request(client_socket);
            close(client_socket);
            exit(0);
        } else {
            // In the parent process
            close(client_socket); // Close the client socket in parent
        }
    }

    close(server_socket);
    return 0;
}

void handle_request(int client_socket) {
    char buffer[BUFFER_SIZE];
    int bytes_read = read(client_socket, buffer, BUFFER_SIZE - 1);
    buffer[bytes_read] = '\0'; // Null-terminate the string

    printf("Received request:\n%s\n", buffer);

    // Simple parsing of the HTTP GET request
    if (strstr(buffer, "GET") != NULL) {
        send_response(client_socket, "HTTP/1.1 200 OK", "text/html", HTML_FILE);
    } else {
        send_response(client_socket, "HTTP/1.1 404 Not Found", "text/html", "<html><body><h1>404 Not Found</h1></body></html>");
    }
}

void send_response(int client_socket, const char *status, const char *content_type, const char *body) {
    char response[BUFFER_SIZE];
    char file_buffer[BUFFER_SIZE] = { 0 };
    
    // Handling the case where the body is a file to serve
    if (strcmp(body, HTML_FILE) == 0) {
        int file = open(body, O_RDONLY);
        if (file < 0) {
            perror("Could not open the file");
            snprintf(file_buffer, sizeof(file_buffer), "<html><body><h1>500 Internal Server Error</h1></body></html>");
            body = file_buffer; // Fallback to a generic error message
        } else {
            read(file, file_buffer, sizeof(file_buffer) - 1);
            close(file);
            body = file_buffer;
        }
    }

    // Create the HTTP response
    snprintf(response, sizeof(response),
             "%s\r\n"
             "Content-Type: %s\r\n"
             "Content-Length: %zu\r\n"
             "Connection: close\r\n"
             "\r\n"
             "%s",
             status, content_type, strlen(body), body);

    // Send the response to the client
    write(client_socket, response, strlen(response));
}