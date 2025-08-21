//GPT-4o-mini DATASET v1.0 Category: Socket programming ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define BACKLOG 5

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    int bytes_received;

    // Send welcome message
    char *welcome_msg = "Welcome to the Genius Server! Type 'exit' to disconnect.\n";
    send(client_socket, welcome_msg, strlen(welcome_msg), 0);
  
    while (1) {
        // Receive data from client
        bytes_received = recv(client_socket, buffer, sizeof(buffer) - 1, 0);
        if (bytes_received <= 0) {
            perror("recv failed or connection closed");
            break;
        }

        // Null terminate the received data
        buffer[bytes_received] = '\0';
        printf("Received from client: %s", buffer);

        // Check if the client wants to exit
        if (strcmp(buffer, "exit\n") == 0) {
            char *exit_msg = "Disconnecting. Goodbye!\n";
            send(client_socket, exit_msg, strlen(exit_msg), 0);
            break;
        }
        
        // Send back the received message to the client
        send(client_socket, buffer, bytes_received, 0);
    }

    // Clean up and close the socket
    close(client_socket);
}

int main() {
    int server_fd, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_size;

    // Create a socket
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Prepare the sockaddr_in structure
    server_addr.sin_family = AF_INET; // IPv4
    server_addr.sin_addr.s_addr = INADDR_ANY; // Any incoming address
    server_addr.sin_port = htons(PORT); // Port

    // Bind the socket
    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(server_fd, BACKLOG) < 0) {
        perror("Listen failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d\n", PORT);

    while (1) {
        // Accept a connection
        addr_size = sizeof(client_addr);
        if ((client_socket = accept(server_fd, (struct sockaddr *)&client_addr, &addr_size)) < 0) {
            perror("Accept failed");
            continue; // Continue accepting next connection
        }

        printf("Client connected: %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        // Handle this client in a new function
        handle_client(client_socket);
        printf("Client disconnected: %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));
    }

    // Close the server socket
    close(server_fd);
    return 0;
}