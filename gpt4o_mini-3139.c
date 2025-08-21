//GPT-4o-mini DATASET v1.0 Category: Networking ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define BACKLOG 10

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    int read_size;

    // Send greeting to the client
    const char *greeting = "Welcome to the Artistic Server! Send me your message!";
    send(client_socket, greeting, strlen(greeting), 0);

    // Keep receiving messages from the client
    while ((read_size = recv(client_socket, buffer, sizeof(buffer), 0)) > 0) {
        buffer[read_size] = '\0'; // Null-terminate the string
        printf("Received from client: %s\n", buffer);

        // Echo the message back to the client
        send(client_socket, buffer, read_size, 0);
    }

    if (read_size == -1) {
        perror("recv failed");
    }

    printf("Client disconnected.\n");
    close(client_socket);
}

void start_server() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);

    // Create socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Configure server address struct
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY; // Bind to any available interface
    server_addr.sin_port = htons(PORT);

    // Bind the socket to the address
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(server_socket, BACKLOG) < 0) {
        perror("Listen failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    printf("Artistic Server Started! Listening on port %d...\n", PORT);

    // Accept incoming connections and handle clients
    while ((client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addr_len)) >= 0) {
        printf("Client connected!\n");
        handle_client(client_socket);
    }

    if (client_socket < 0) {
        perror("Accept failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    // Close the server socket
    close(server_socket);
}

int main() {
    start_server();
    return 0;
}