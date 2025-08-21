//GPT-4o-mini DATASET v1.0 Category: Simple Web Server ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define MAX_PENDING_CONNECTIONS 10
#define HTML_HEADER "HTTP/1.1 200 OK\nContent-Type: text/html\n\n"
#define HTML_BODY "<html><head><title>Apocalypse Web Server</title></head>" \
    "<body><h1>Welcome to the Last Bastion</h1><p>Life as we knew it is over.</p>" \
    "<p>But you have found a fragment of hope in this server.</p></body></html>"

void handle_client(int client_socket);

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_len = sizeof(client_addr);
    char buffer[BUFFER_SIZE];

    // Create socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Unable to create socket");
        exit(EXIT_FAILURE);
    }

    // Prepare address structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY; // Listen on all interfaces
    server_addr.sin_port = htons(PORT);

    // Bind the socket
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Failed to bind socket");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    // Start listening for incoming connections
    if (listen(server_socket, MAX_PENDING_CONNECTIONS) < 0) {
        perror("Failed to listen on socket");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    printf("The Last Bastion Web Server is up and running on port %d...\n", PORT);

    while (1) {
        // Accept an incoming connection
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_addr_len);
        if (client_socket < 0) {
            perror("Failed to accept connection");
            continue; // Continue accepting other connections
        }

        printf("Connection accepted from %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        // Handle client request
        handle_client(client_socket);
        
        // Close the client socket
        close(client_socket);
        printf("Closed connection from %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));
    }

    // Close the server socket (won't be reached in this infinite loop)
    close(server_socket);
    return 0;
}

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    int read_size;

    // Read request from the client
    read_size = read(client_socket, buffer, sizeof(buffer) - 1);
    if (read_size < 0) {
        perror("Failed to read from client");
        return;
    }

    buffer[read_size] = '\0'; // Null-terminate the buffer
    printf("Received request:\n%s\n", buffer);

    // Send response to the client
    write(client_socket, HTML_HEADER, strlen(HTML_HEADER));
    write(client_socket, HTML_BODY, strlen(HTML_BODY));
}