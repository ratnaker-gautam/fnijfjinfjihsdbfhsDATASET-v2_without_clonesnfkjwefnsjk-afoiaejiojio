//GPT-4o-mini DATASET v1.0 Category: Simple Web Server ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void handle_client(int client_socket);
char* get_response(const char* status, const char* content_type, const char* body);

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);

    // Create socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("Failed to create socket");
        exit(EXIT_FAILURE);
    }

    // Prepare the server address structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket
    if (bind(server_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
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

    printf("🌀 Simple Web Server is running on port %d... 🌐\n", PORT);

    while (1) {
        // Accept a new connection
        if ((client_socket = accept(server_socket, (struct sockaddr*)&client_addr, &addr_len)) < 0) {
            perror("Accept failed");
            continue;
        }

        handle_client(client_socket);
    }

    // Close the server socket
    close(server_socket);
    return 0;
}

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    memset(buffer, 0, sizeof(buffer));

    // Read request from client
    read(client_socket, buffer, sizeof(buffer));

    printf("📡 Received request:\n%s\n", buffer);

    // Prepare a simple response
    if (strstr(buffer, "GET / ") != NULL) {
        char* response = get_response("HTTP/1.1 200 OK", "text/html", "<html><body><h1>Welcome to the mind-bending web server!</h1><p>🌟 Enjoy your stay! 🌟</p></body></html>");
        write(client_socket, response, strlen(response));
        free(response);
    } else {
        char* response = get_response("HTTP/1.1 404 Not Found", "text/html", "<html><body><h1>404 - Not Found</h1></body></html>");
        write(client_socket, response, strlen(response));
        free(response);
    }

    // Close the client socket
    close(client_socket);
}

char* get_response(const char* status, const char* content_type, const char* body) {
    const int header_size = 512;
    char* response = (char*)malloc(header_size);
    snprintf(response, header_size, "%s\r\nContent-Type: %s\r\nContent-Length: %zu\r\n\r\n%s",
             status, content_type, strlen(body), body);
    return response;
}