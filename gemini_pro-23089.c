//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

// Constants
#define PORT 8080
#define BUFFER_SIZE 1024

// Function to handle client connections
void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];

    // Receive message from client
    int bytes_received = recv(client_socket, buffer, BUFFER_SIZE, 0);
    if (bytes_received < 0) {
        perror("recv");
        close(client_socket);
        return;
    }

    // Print client message
    printf("Client: %s\n", buffer);

    // Send response to client
    char response[BUFFER_SIZE] = "Hello from server!";
    int bytes_sent = send(client_socket, response, strlen(response), 0);
    if (bytes_sent < 0) {
        perror("send");
        close(client_socket);
        return;
    }

    // Close client socket
    close(client_socket);
}

// Main function
int main() {
    // Create server socket
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Set server socket options
    struct sockaddr_in server_address;
    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(PORT);
    server_address.sin_addr.s_addr = INADDR_ANY;

    // Bind server socket to address
    if (bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
        perror("bind");
        return EXIT_FAILURE;
    }

    // Listen for client connections
    if (listen(server_socket, 5) < 0) {
        perror("listen");
        return EXIT_FAILURE;
    }

    printf("Server listening on port %d\n", PORT);

    // Accept client connections
    while (1) {
        int client_socket = accept(server_socket, NULL, NULL);
        if (client_socket < 0) {
            perror("accept");
            continue;
        }

        // Handle client connection in a separate thread
        pthread_t thread;
        pthread_create(&thread, NULL, (void *(*)(void *))handle_client, (void *)client_socket);
    }

    // Close server socket
    close(server_socket);

    return EXIT_SUCCESS;
}