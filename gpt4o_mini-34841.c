//GPT-4o-mini DATASET v1.0 Category: Simple Web Server ; Style: modular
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
void send_response(int client_socket, const char *status, const char *content_type, const char *body);
void log_request(const char *request);

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);

    // Create socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Prepare the sockaddr_in structure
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
    if (listen(server_socket, 3) < 0) {
        perror("Listen failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    printf("Server is running on port %d\n", PORT);

    while (1) {
        // Accept incoming connection
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addr_len);
        if (client_socket < 0) {
            perror("Accept failed");
            continue;
        }

        handle_client(client_socket);
        close(client_socket);
    }

    close(server_socket);
    return 0;
}

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];

    // Read request from client
    read(client_socket, buffer, sizeof(buffer) - 1);
    log_request(buffer);

    // Create a simple response
    const char *response_body = "<html><body><h1>Hello, World!</h1></body></html>";
    send_response(client_socket, "HTTP/1.1 200 OK", "text/html", response_body);
}

void send_response(int client_socket, const char *status, const char *content_type, const char *body) {
    char response[BUFFER_SIZE];
    int body_length = strlen(body);

    // Create a complete HTTP response
    sprintf(response, "%s\r\nContent-Type: %s\r\nContent-Length: %d\r\n\r\n%s",
            status, content_type, body_length, body);

    // Send response to client
    write(client_socket, response, strlen(response));
}

void log_request(const char *request) {
    FILE *log_file = fopen("server.log", "a");
    if (log_file) {
        fprintf(log_file, "Received request:\n%s\n\n", request);
        fclose(log_file);
    } else {
        perror("Failed to open log file");
    }
}