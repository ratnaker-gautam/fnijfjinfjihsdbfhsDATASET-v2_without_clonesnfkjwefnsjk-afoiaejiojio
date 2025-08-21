//GPT-4o-mini DATASET v1.0 Category: Simple Web Server ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define RESPONSE_TEMPLATE "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n%s"
#define DEFAULT_HTML "<html><body><h1>Hello, World!</h1></body></html>"

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    int bytes_received = read(client_socket, buffer, BUFFER_SIZE - 1);
    
    if (bytes_received < 0) {
        perror("Failed to read from socket");
        close(client_socket);
        return;
    }

    buffer[bytes_received] = '\0'; // Null-terminate the buffer

    // Prepare and send response
    char *response_content = DEFAULT_HTML; // You can modify this for different responses
    char response[BUFFER_SIZE];
    snprintf(response, sizeof(response), RESPONSE_TEMPLATE, response_content);

    write(client_socket, response, strlen(response));
    close(client_socket);
}

int main(int argc, char *argv[]) {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_len = sizeof(client_addr);

    // Create socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Setup server address structure
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY; // Accept connections from any IP
    server_addr.sin_port = htons(PORT); // Convert port number to network byte order

    // Bind socket to the address
    if (bind(server_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(server_socket, 5) < 0) {
        perror("Listen failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    printf("Listening on port %d...\n", PORT);
    
    // Main server loop
    while (1) {
        // Accept a new connection
        client_socket = accept(server_socket, (struct sockaddr*)&client_addr, &client_addr_len);
        if (client_socket < 0) {
            perror("Accept failed");
            continue; // Continue to the next iteration
        }

        printf("Accepted a connection.\n");

        // Handle the client in a separate function
        handle_client(client_socket);
    }

    // Cleanup
    close(server_socket);
    return 0;
}