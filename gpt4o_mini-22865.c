//GPT-4o-mini DATASET v1.0 Category: Networking ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    int bytes_read;

    // Send a welcome message to the client
    const char *welcome_message = "Welcome to the introspective server!\n";
    send(client_socket, welcome_message, strlen(welcome_message), 0);

    while ((bytes_read = recv(client_socket, buffer, sizeof(buffer) - 1, 0)) > 0) {
        buffer[bytes_read] = '\0'; // Null-terminate the received string

        // Log received data to the console
        printf("Received message: %s\n", buffer);

        // Echo the received message back to the client
        send(client_socket, buffer, bytes_read, 0);
    }

    if (bytes_read == -1) {
        perror("recv");
    }

    // Close the client socket
    close(client_socket);
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);

    // Creating the socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Configure server address structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket to the specified port
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    // Start listening for incoming connections
    if (listen(server_socket, 3) == -1) {
        perror("listen");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    printf("Server is running on port %d... Waiting for connections.\n", PORT);

    while (1) {
        // Accept a new client connection
        if ((client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addr_len)) == -1) {
            perror("accept");
            continue; // Move to the next iteration to accept another connection
        }

        printf("Accepted a new client connection.\n");

        // Handle communication with the client
        handle_client(client_socket);
        
        // Optionally log that the client has disconnected
        printf("Client disconnected. Waiting for new connections...\n");
    }

    // Close the server socket (not reached in this infinite loop)
    close(server_socket);
    return 0;
}