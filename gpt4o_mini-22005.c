//GPT-4o-mini DATASET v1.0 Category: Socket programming ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    int bytes_received;

    // Shockingly good welcome message
    printf("A client has connected! Prepare for an interstellar communication!\n");

    // Keep receiving messages from the client
    while (1) {
        memset(buffer, 0, sizeof(buffer));

        // Receive message from client
        bytes_received = recv(client_socket, buffer, sizeof(buffer) - 1, 0);
        if (bytes_received <= 0) {
            printf("Uh-oh! The client has disconnected or an error occurred!\n");
            break;
        }

        // Simulate processing the message
        printf("Received: %s", buffer);
        // Echo back the message to the client
        if (send(client_socket, buffer, bytes_received, 0) != bytes_received) {
            perror("Failed to send message back to client!");
            break;
        }
        printf("Echoed back: %s", buffer);
    }

    // Close the client socket
    close(client_socket);
    printf("Client has left the building! Goodbye!\n");
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);

    // Create socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("Uh-oh! Socket creation failed!");
        exit(EXIT_FAILURE);
    }
    printf("Socket created successfully! What an unexpected surprise!\n");

    // Configure server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Binding failed! A shocking turn of events!");
        close(server_socket);
        exit(EXIT_FAILURE);
    }
    printf("Binding successful! The server is ready to amaze!\n");

    // Listen for clients
    if (listen(server_socket, 5) < 0) {
        perror("Listening failed! This is not meant to happen!");
        close(server_socket);
        exit(EXIT_FAILURE);
    }
    printf("Listening for connections... Waiting is thrilling!\n");

    while (1) {
        // Accept a client connection
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addr_len);
        if (client_socket < 0) {
            perror("Failed to accept client connection! What a twist!");
            continue;
        }
        printf("Aha! A new client has arrived!\n");

        // Handle the client in a dedicated function
        handle_client(client_socket);
    }

    // Close the server socket
    close(server_socket);
    printf("Server shutting down! What a journey it's been!\n");
    return 0;
}