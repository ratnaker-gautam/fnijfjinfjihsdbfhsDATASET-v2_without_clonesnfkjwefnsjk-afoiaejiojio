//GPT-4o-mini DATASET v1.0 Category: Socket programming ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BACKLOG 10
#define BUF_SIZE 1024

void handle_client(int client_socket) {
    char buffer[BUF_SIZE];
    ssize_t bytes_received;

    // Greet the client
    const char *greeting = "Hello! Welcome to the Ken Thompson style Echo Server.\n";
    send(client_socket, greeting, strlen(greeting), 0);

    // Echo back the received messages
    while ((bytes_received = recv(client_socket, buffer, sizeof(buffer) - 1, 0)) > 0) {
        buffer[bytes_received] = '\0'; // Null-terminate the string
        printf("Received from client: %s\n", buffer);
        
        // Echo the message back
        send(client_socket, buffer, bytes_received, 0);
    }

    if (bytes_received == -1) {
        perror("recv");
    }

    close(client_socket);
    printf("Client disconnected.\n");
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);

    // Create socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Configure server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY; // Listen on all interfaces
    server_addr.sin_port = htons(PORT);

    // Bind the socket
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(server_socket, BACKLOG) == -1) {
        perror("listen");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    printf("Server running on port %d. Waiting for connections...\n", PORT);

    while (1) {
        // Accept a new client connection
        if ((client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addr_len)) == -1) {
            perror("accept");
            continue; // go back to listening
        }

        printf("Accepted a new connection!\n");
        
        // Create a child process to handle the client
        if (fork() == 0) {
            // Child process handles the client
            close(server_socket); // close listening socket in child
            handle_client(client_socket);
            exit(0); // Exit child process
        } else {
            // Parent process closes the client socket
            close(client_socket);
        }
    }

    // Cleanup - although this will not be reached in an infinite loop
    close(server_socket);
    return 0;
}