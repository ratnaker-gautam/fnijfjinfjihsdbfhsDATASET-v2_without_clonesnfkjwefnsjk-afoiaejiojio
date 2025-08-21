//GPT-4o-mini DATASET v1.0 Category: Socket programming ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    int bytesRead;

    while (1) {
        memset(buffer, 0, sizeof(buffer));
        
        bytesRead = read(client_socket, buffer, sizeof(buffer) - 1);
        if (bytesRead < 0) {
            perror("Error reading from client");
            break;
        }

        // If 'exit' command is received, close the connection
        if (strncmp(buffer, "exit", 4) == 0) {
            printf("Client has exited.\n");
            break;
        }

        printf("Received from client: %s", buffer);

        // Echo the message back to client
        write(client_socket, buffer, bytesRead);
    }

    close(client_socket);
    exit(0);
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_address, client_address;
    socklen_t client_addr_len = sizeof(client_address);
    
    // Create a socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Configure server address
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY; 
    server_address.sin_port = htons(PORT);

    // Bind the socket
    if (bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
        perror("Bind failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    // Start listening for clients
    if (listen(server_socket, 5) < 0) {
        perror("Listen failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d...\n", PORT);

    while (1) {
        // Accept a client connection
        client_socket = accept(server_socket, (struct sockaddr *)&client_address, &client_addr_len);
        if (client_socket < 0) {
            perror("Accept failed");
            continue; // Continue to listen for other clients
        }

        printf("Accepted a new client connection...\n");

        // Fork a process to handle the client
        if (fork() == 0) {
            close(server_socket); // Child does not need the server socket
            handle_client(client_socket); // Handle client connection
        }
        close(client_socket); // Parent closes its copy of client socket
    }

    close(server_socket); // Close server socket when done
    return 0;
}