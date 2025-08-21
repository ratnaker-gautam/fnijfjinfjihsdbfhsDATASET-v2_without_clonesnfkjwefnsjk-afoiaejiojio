//GPT-4o-mini DATASET v1.0 Category: Socket programming ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void error_handling(const char *message) {
    perror(message);
    exit(EXIT_FAILURE);
}

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    ssize_t read_size;

    // Send welcome message to the client
    const char *welcome_message = "Welcome to the magical echo server!\n";
    send(client_socket, welcome_message, strlen(welcome_message), 0);

    while ((read_size = recv(client_socket, buffer, BUFFER_SIZE - 1, 0)) > 0) {
        buffer[read_size] = '\0'; // Null-terminate the received string
        printf("Received: %s", buffer);

        // Echo back the received message
        send(client_socket, buffer, read_size, 0);
    }

    if (read_size == -1) {
        error_handling("recv failed");
    }

    printf("Client disconnected.\n");
    close(client_socket);
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_address, client_address;
    socklen_t addr_len = sizeof(client_address);

    // Create socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == 0) {
        error_handling("Socket creation error");
    }

    // Set up the server address structure
    server_address.sin_family = AF_INET; // IPv4
    server_address.sin_addr.s_addr = INADDR_ANY; // Accept requests from any address
    server_address.sin_port = htons(PORT); // Convert to network byte order

    // Bind the socket to the specified PORT
    if (bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
        error_handling("Bind failed");
    }

    // Start listening for incoming connections
    if (listen(server_socket, 3) < 0) {
        error_handling("Listen failed");
    }
    printf("Magical Echo Server is listening on port %d...\n", PORT);

    while (1) {
        // Accept a connection
        client_socket = accept(server_socket, (struct sockaddr *)&client_address, &addr_len);
        if (client_socket < 0) {
            error_handling("Accept failed");
        }
        printf("New client connected!\n");

        // Create a new process to handle the client
        if (fork() == 0) {
            // Child process
            close(server_socket); // Close the server socket in the child process
            handle_client(client_socket);
            exit(0); // Exit child process after handling the client
        } else {
            // Parent process
            close(client_socket); // Close the client socket in the parent process
        }
    }

    // Cleanup (this part will never be reached in this infinite loop)
    close(server_socket);
    return 0;
}