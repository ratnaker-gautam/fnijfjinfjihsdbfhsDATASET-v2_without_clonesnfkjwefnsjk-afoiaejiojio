//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_LINE 1024

// Function to handle client requests
void handle_client(int socket_fd) {
    char buffer[MAX_LINE];

    // Read the request from the client
    int bytes_received = read(socket_fd, buffer, MAX_LINE);
    if (bytes_received < 0) {
        perror("Error reading from client");
        close(socket_fd);
        return;
    }

    // Process the request
    char response[MAX_LINE];
    snprintf(response, MAX_LINE, "Hello, client! You sent the message: %s", buffer);

    // Send the response to the client
    int bytes_sent = write(socket_fd, response, strlen(response));
    if (bytes_sent < 0) {
        perror("Error writing to client");
        close(socket_fd);
        return;
    }

    // Close the client socket
    close(socket_fd);
}

int main() {
    // Create the server socket
    int server_socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket_fd < 0) {
        perror("Error creating server socket");
        return EXIT_FAILURE;
    }

    // Set the server socket to be reusable
    int enable_reuse = 1;
    if (setsockopt(server_socket_fd, SOL_SOCKET, SO_REUSEADDR, &enable_reuse, sizeof(enable_reuse)) < 0) {
        perror("Error setting SO_REUSEADDR");
        close(server_socket_fd);
        return EXIT_FAILURE;
    }

    // Bind the server socket to the port
    struct sockaddr_in server_address;
    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(PORT);

    if (bind(server_socket_fd, (struct sockaddr *) &server_address, sizeof(server_address)) < 0) {
        perror("Error binding server socket to port");
        close(server_socket_fd);
        return EXIT_FAILURE;
    }

    // Listen for client connections
    if (listen(server_socket_fd, 5) < 0) {
        perror("Error listening for client connections");
        close(server_socket_fd);
        return EXIT_FAILURE;
    }

    printf("Server listening on port %d\n", PORT);

    // Accept client connections and handle them in a loop
    while (1) {
        // Accept a client connection
        int client_socket_fd = accept(server_socket_fd, NULL, NULL);
        if (client_socket_fd < 0) {
            perror("Error accepting client connection");
            continue;
        }

        // Handle the client request in a separate thread
        pthread_t thread_id;
        pthread_create(&thread_id, NULL, (void *) handle_client, (void *) client_socket_fd);
    }

    // Close the server socket
    close(server_socket_fd);

    return EXIT_SUCCESS;
}