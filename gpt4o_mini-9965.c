//GPT-4o-mini DATASET v1.0 Category: Simple Web Server ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    read(client_socket, buffer, sizeof(buffer) - 1);
    printf("Received request:\n%s\n", buffer);

    // Simple response structure
    const char *header_template = "HTTP/1.1 %s\r\nContent-Type: text/html\r\n\r\n";
    const char *response_body;

    // Check the request path
    if (strncmp(buffer, "GET / HTTP/1.1", 15) == 0) {
        response_body = "<html><body><h1>Welcome to the Simple Web Server!</h1></body></html>";
        char response[BUFFER_SIZE];

        // Build the HTTP response
        snprintf(response, sizeof(response), header_template, "200 OK");
        strcat(response, response_body);
        // Send the HTTP response
        send(client_socket, response, strlen(response), 0);
    } else {
        response_body = "<html><body><h1>404 Not Found</h1><p>The requested resource was not found.</p></body></html>";
        char response[BUFFER_SIZE];

        // Build the HTTP response
        snprintf(response, sizeof(response), header_template, "404 Not Found");
        strcat(response, response_body);
        // Send the HTTP response
        send(client_socket, response, strlen(response), 0);
    }

    close(client_socket);
}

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

    // Setup server address struct
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind socket to the port
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    // Start listening for incoming connections
    if (listen(server_socket, 3) < 0) {
        perror("Listen failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }
    
    printf("Simple Web Server is running on port %d...\n", PORT);

    // Main server loop to accept and handle clients
    while (1) {
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addr_len);
        if (client_socket < 0) {
            perror("Accept failed");
            continue;
        }

        handle_client(client_socket);
    }

    // Cleanup and close the server socket (unreachable in this example)
    close(server_socket);
    return 0;
}