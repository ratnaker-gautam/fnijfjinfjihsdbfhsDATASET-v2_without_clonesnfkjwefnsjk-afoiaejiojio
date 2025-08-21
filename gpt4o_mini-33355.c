//GPT-4o-mini DATASET v1.0 Category: Socket programming ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

// Function to handle errors
void handleError(const char* msg) {
    perror(msg);
    exit(1);
}

// Function to create and return a server socket
int createServerSocket() {
    int server_fd;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);

    // Create socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        handleError("Socket creation failed");
    }

    // Forcefully attaching socket to the PORT
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        handleError("Setsockopt failed");
    }

    // Define the type of socket created
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Bind the socket to the PORT
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        handleError("Bind failed");
    }

    // Start listening for the connections
    if (listen(server_fd, 3) < 0) {
        handleError("Listen failed");
    }

    return server_fd;
}

// Function to handle client connection
void handleClient(int client_socket) {
    char buffer[BUFFER_SIZE];
    int bytes_read;

    // Send a welcome message to the client
    char *welcome_message = "Welcome to the Echo Server. Type 'exit' to disconnect.\n";
    send(client_socket, welcome_message, strlen(welcome_message), 0);

    // Echo loop
    while ((bytes_read = recv(client_socket, buffer, BUFFER_SIZE, 0)) > 0) {
        buffer[bytes_read] = '\0'; // Null terminate the buffer

        // Check for exit command
        if (strncmp(buffer, "exit", 4) == 0) {
            break;
        }

        // Send back the received data
        send(client_socket, buffer, bytes_read, 0);
    }

    close(client_socket);
    printf("Client disconnected\n");
}

// Main function
int main() {
    int server_fd = createServerSocket();
    printf("Server is listening on port %d...\n", PORT);

    while (1) {
        struct sockaddr_in client_address;
        socklen_t addrlen = sizeof(client_address);
        int client_socket;

        // Accept new client connection
        if ((client_socket = accept(server_fd, (struct sockaddr *)&client_address, &addrlen)) < 0) {
            handleError("Accept failed");
        }
        
        printf("New client connected.\n");

        // Handle client connection
        handleClient(client_socket);
    }

    // Cleanup resources
    close(server_fd);
    return 0;
}