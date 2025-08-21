//GPT-4o-mini DATASET v1.0 Category: Networking ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

// Define constants
#define PORT 8080
#define BUFFER_SIZE 1024
#define BACKLOG 5

// Function to handle client connection
void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    int bytes_read;

    // Sending welcome message to the client
    char *welcome_msg = "Welcome to the Echo Server!\nType 'exit' to disconnect.\n";
    send(client_socket, welcome_msg, strlen(welcome_msg), 0);

    // Echoing back messages from the client
    while (1) {
        memset(buffer, 0, BUFFER_SIZE);
        bytes_read = recv(client_socket, buffer, BUFFER_SIZE - 1, 0);
        
        if (bytes_read <= 0) {
            // If connection is closed or an error occurred
            printf("Client disconnected or an error occurred.\n");
            break;
        }

        printf("Received: %s", buffer);
        
        // Check if the client wants to exit
        if (strncmp(buffer, "exit", 4) == 0) {
            printf("Client requested to exit.\n");
            break;
        }

        // Echoing back the received message
        send(client_socket, buffer, bytes_read, 0);
    }

    // Closing client socket
    close(client_socket);
    printf("Client socket closed.\n");
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);

    // Creating socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Prepare the sockaddr_in structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Binding the socket
    if (bind(server_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    // Listening for incoming connections
    if (listen(server_socket, BACKLOG) < 0) {
        perror("Listen failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d...\n", PORT);

    // Accepting client connections
    while (1) {
        client_socket = accept(server_socket, (struct sockaddr*)&client_addr, &addr_len);
        if (client_socket < 0) {
            perror("Accept failed");
            close(server_socket);
            exit(EXIT_FAILURE);
        }

        // Handle client connection
        printf("Client connected: %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));
        handle_client(client_socket);
    }

    // Closing server socket
    close(server_socket);
    printf("Server socket closed.\n");

    return 0;
}