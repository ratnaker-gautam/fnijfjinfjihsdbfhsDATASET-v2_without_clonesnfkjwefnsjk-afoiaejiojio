//GPT-4o-mini DATASET v1.0 Category: Client Server Application ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_CLIENTS 5
#define BUFFER_SIZE 1024

void error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

// Function to handle client communications
void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    int bytes_read;

    while ((bytes_read = read(client_socket, buffer, sizeof(buffer) - 1)) > 0) {
        buffer[bytes_read] = '\0'; // Null-terminate the buffer
        printf("Received from client: %s\n", buffer);
        
        // Simple echo server functionality
        write(client_socket, buffer, bytes_read); 
    }

    if (bytes_read < 0) {
        error("Error reading from socket");
    }

    close(client_socket);
    printf("Client disconnected.\n");
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_len = sizeof(client_addr);

    // Create socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        error("Could not create socket");
    }
    printf("Socket created successfully.\n");

    // Setting up the server address structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket
    if (bind(server_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        error("Binding failed");
    }
    printf("Binding done on port %d.\n", PORT);

    // Start listening for incoming connections
    if (listen(server_socket, MAX_CLIENTS) < 0) {
        error("Error on listen");
    }
    printf("Server listening for incoming connections...\n");

    // Main server loop to accept clients
    while (1) {
        client_socket = accept(server_socket, (struct sockaddr*)&client_addr, &client_addr_len);
        if (client_socket < 0) {
            error("Error on accept");
        }
        printf("New client connected.\n");
        
        // Handle the connected client using fork
        if (fork() == 0) {
            // Child process
            close(server_socket); // Close the server socket in the child
            handle_client(client_socket);
            exit(0);
        }
        // Parent process
        close(client_socket); // Close the client socket in the parent
    }

    close(server_socket);
    return 0;
}