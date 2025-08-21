//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: Alan Turing
// Alan Turing C Client Server Application

// Preprocessor directives
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// Constants
#define PORT 8080
#define MAXLINE 1024

// Function to create a socket and listen for connections
int create_server_socket() {
    int server_socket;

    // Create a socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Set the socket options
    int opt = 1;
    if (setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt)) == -1) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    // Bind the socket to the port
    struct sockaddr_in server_address;
    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(PORT);
    if (bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) == -1) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    // Listen for connections
    if (listen(server_socket, 5) == -1) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    return server_socket;
}

// Function to accept a connection and handle the client
void handle_client(int client_socket) {
    char buffer[MAXLINE];

    // Receive the message from the client
    int n = read(client_socket, buffer, MAXLINE);
    if (n == -1) {
        perror("read");
        exit(EXIT_FAILURE);
    }

    // Print the message from the client
    printf("Message received from client: %s\n", buffer);

    // Send a message back to the client
    char *message = "Hello from the server!\n";
    n = write(client_socket, message, strlen(message));
    if (n == -1) {
        perror("write");
        exit(EXIT_FAILURE);
    }

    // Close the client socket
    close(client_socket);
}

// Main function
int main() {
    // Create the server socket
    int server_socket = create_server_socket();

    // Loop forever, accepting and handling connections
    while (1) {
        // Accept a connection
        struct sockaddr_in client_address;
        socklen_t client_address_len = sizeof(client_address);
        int client_socket = accept(server_socket, (struct sockaddr *)&client_address, &client_address_len);
        if (client_socket == -1) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        // Handle the client
        handle_client(client_socket);
    }

    // Close the server socket
    close(server_socket);

    return 0;
}