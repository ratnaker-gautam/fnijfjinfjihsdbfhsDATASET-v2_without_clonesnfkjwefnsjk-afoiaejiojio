//GPT-4o-mini DATASET v1.0 Category: Simple Web Server ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BACKLOG 5
#define BUF_SIZE 1024

// Function to handle errors
void handle_error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

// Function to send the HTTP response
void send_response(int client_socket) {
    const char *http_response =
        "HTTP/1.1 200 OK\r\n"
        "Content-Type: text/html\r\n"
        "Connection: close\r\n"
        "\r\n"
        "<html>"
        "<head><title>Simple Web Server</title></head>"
        "<body><h1>Welcome to the Simple Web Server!</h1>"
        "<p>This page was served by a simple C web server.</p>"
        "</body></html>";
    
    send(client_socket, http_response, strlen(http_response), 0);
}

// Function to start the web server
void start_server() {
    int server_fd, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);
    char buffer[BUF_SIZE];

    // Create socket
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        handle_error("socket creation failed");
    }

    // Set socket options
    int opt = 1;
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
        handle_error("setsockopt failed");
    }

    // Initialize server address structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket to the port
    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        handle_error("bind failed");
    }

    // Listen for incoming connections
    if (listen(server_fd, BACKLOG) < 0) {
        handle_error("listen failed");
    }

    printf("Server is listening on port %d...\n", PORT);

    // Main server loop
    while (1) {
        // Accept client connection
        if ((client_socket = accept(server_fd, (struct sockaddr *)&client_addr, &addr_len)) < 0) {
            perror("accept failed");
            continue; // To accept the next connection if there's an error
        }

        // Clear the buffer
        memset(buffer, 0, BUF_SIZE);

        // Read the request from the client
        read(client_socket, buffer, BUF_SIZE - 1);
        printf("Received request:\n%s\n", buffer);

        // Send the HTTP response
        send_response(client_socket);

        // Close the client socket
        close(client_socket);
    }

    // Close the server socket
    close(server_fd);
}

int main() {
    start_server();
    return 0;
}