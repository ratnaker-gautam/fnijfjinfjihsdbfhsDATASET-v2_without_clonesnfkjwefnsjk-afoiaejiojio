//GEMINI-pro DATASET v1.0 Category: Networking ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

// Constants
#define BUF_SIZE 1024
#define SERVER_PORT 8000

// Function prototypes
void error_handler(const char *message);
void handle_client(int client_socket);

// Main function
int main(int argc, char *argv[]) {
    // Check for correct number of arguments
    if (argc != 2) {
        error_handler("Usage: ./server <server_ip_address>");
    }

    // Create and bind socket
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        error_handler("Error creating socket");
    }

    // Specify server address and port
    struct sockaddr_in server_address;
    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = inet_addr(argv[1]);
    server_address.sin_port = htons(SERVER_PORT);

    if (bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) == -1) {
        error_handler("Error binding socket");
    }

    // Listen for incoming connections
    if (listen(server_socket, 5) == -1) {
        error_handler("Error listening for connections");
    }

    printf("Server is listening on %s:%d\n", argv[1], SERVER_PORT);

    // Accept incoming connections and handle them in a loop
    struct sockaddr_in client_address;
    socklen_t client_address_len = sizeof(client_address);
    while (1) {
        int client_socket = accept(server_socket, (struct sockaddr *)&client_address, &client_address_len);
        if (client_socket == -1) {
            error_handler("Error accepting connection");
        }

        printf("Client connected from %s:%d\n", inet_ntoa(client_address.sin_addr), ntohs(client_address.sin_port));

        // Create a new thread to handle the client
        handle_client(client_socket);
    }

    // Close the server socket
    close(server_socket);

    return 0;
}

// Function to handle incoming client connections
void handle_client(int client_socket) {
    char buffer[BUF_SIZE];

    // Receive data from the client
    int bytes_received = recv(client_socket, buffer, BUF_SIZE, 0);
    if (bytes_received == -1) {
        error_handler("Error receiving data from client");
    }

    // Process the received data
    printf("Received data from client: %s\n", buffer);

    // Send data back to the client
    char *response = "Hello from the server!";
    int bytes_sent = send(client_socket, response, strlen(response), 0);
    if (bytes_sent == -1) {
        error_handler("Error sending data to client");
    }

    // Close the client socket
    close(client_socket);
}

// Function to handle errors
void error_handler(const char *message) {
    perror(message);
    exit(EXIT_FAILURE);
}