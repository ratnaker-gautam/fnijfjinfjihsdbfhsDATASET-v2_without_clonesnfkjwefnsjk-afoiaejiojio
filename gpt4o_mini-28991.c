//GPT-4o-mini DATASET v1.0 Category: Socket programming ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_BUFFER 1024

void serve_client(int client_socket) {
    char buffer[MAX_BUFFER];
    int read_bytes;

    // Read request from client
    read_bytes = read(client_socket, buffer, sizeof(buffer) - 1);
    if (read_bytes < 0) {
        perror("Failed to read from client");
        close(client_socket);
        return;
    }

    // Null-terminate the buffer to safely print the request
    buffer[read_bytes] = '\0';
    printf("Received request:\n%s\n", buffer);

    // Prepare and send a simple HTML response
    const char *http_response = 
        "HTTP/1.1 200 OK\r\n"
        "Content-Type: text/html\r\n"
        "Connection: close\r\n"
        "\r\n"
        "<html>"
        "<head><title>Grateful Server</title></head>"
        "<body><h1>Thank you for visiting our server!</h1>"
        "<p>This is a simple HTTP server written in C.</p>"
        "</body></html>";

    write(client_socket, http_response, strlen(http_response));
    printf("Response sent to client.\n");

    // Close the client socket
    close(client_socket);
    printf("Client socket closed.\n");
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
    printf("Socket created successfully.\n");

    // Set options for the socket
    int opt = 1;
    if (setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        perror("Set socket options failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    // Define the server address structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY; // Accept connections from any address
    server_addr.sin_port = htons(PORT); // Convert port to network byte order

    // Bind the socket to the defined address and port
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }
    printf("Bind successful on port %d\n", PORT);

    // Start listening for incoming connections
    if (listen(server_socket, 3) < 0) {
        perror("Listen failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }
    printf("Listening for connections...\n");

    // Main loop to accept and handle client connections
    while (1) {
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_addr_len);
        if (client_socket < 0) {
            perror("Accept failed");
            break;  // Exit loop on accept error
        }
        printf("Accepted a new connection.\n");

        // Serve client requests
        serve_client(client_socket);
    }

    // Clean up
    close(server_socket);
    printf("Server shutdown gracefully.\n");

    return 0;
}