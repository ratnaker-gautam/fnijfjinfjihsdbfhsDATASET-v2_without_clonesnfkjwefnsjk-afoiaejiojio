//GPT-4o-mini DATASET v1.0 Category: TCP/IP Programming ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <signal.h>

#define PORT 8080
#define BUFFER_SIZE 256
#define BACKLOG 5

// Function to handle client requests
void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    int bytes_received;

    // Send a welcome message to the client
    const char *welcome_msg = "Welcome to the Artistic TCP Server!\n";
    send(client_socket, welcome_msg, strlen(welcome_msg), 0);

    // Infinite loop for handling client messages
    while ((bytes_received = recv(client_socket, buffer, sizeof(buffer), 0)) > 0) {
        buffer[bytes_received] = '\0'; // Null-terminate the received string

        // Logging received message on server
        printf("Message from client: %s\n", buffer);

        // Echoing back the received message
        send(client_socket, buffer, bytes_received, 0);
    }

    // Close the client socket on exit
    printf("Client disconnected.\n");
    close(client_socket);
}

// Signal handler for closing the server gracefully
void handle_sigint(int sig) {
    printf("\nServer shutting down gracefully...\n");
    exit(0);
}

int main() {
    struct sockaddr_in server_addr, client_addr;
    int server_socket, client_socket;
    socklen_t addr_len = sizeof(client_addr);

    // Create socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("Socket creation error");
        exit(EXIT_FAILURE);
    }

    // Set up server address structure
    server_addr.sin_family = AF_INET; // IPv4
    server_addr.sin_addr.s_addr = INADDR_ANY; // Any incoming interface
    server_addr.sin_port = htons(PORT); // Port number

    // Binding the socket to the desired port
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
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

    // Signal handling for graceful shutdown
    signal(SIGINT, handle_sigint);
    printf("Server is listening on port %d...\n", PORT);

    // Main server loop to accept clients
    while (1) {
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addr_len);
        if (client_socket < 0) {
            perror("Accept failed");
            continue;
        }

        // Handle client in a separate function
        handle_client(client_socket);
    }

    // Close the server socket
    close(server_socket);
    return 0;
}