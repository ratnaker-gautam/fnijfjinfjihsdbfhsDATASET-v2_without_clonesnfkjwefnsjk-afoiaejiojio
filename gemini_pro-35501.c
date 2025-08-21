//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

// Constants
#define PORT 9000
#define BUFFER_SIZE 1024

// Function to handle client connections
void handle_client(int client_socket) {
    // Buffer to store the received data
    char buffer[BUFFER_SIZE];

    // Receive data from the client
    int bytes_received = recv(client_socket, buffer, BUFFER_SIZE, 0);
    if (bytes_received < 0) {
        perror("Error receiving data from client");
        close(client_socket);
        return;
    }

    // Process the received data
    printf("Received data from client: %s", buffer);

    // Send a response to the client
    const char *response = "Hello from the server!";
    int bytes_sent = send(client_socket, response, strlen(response), 0);
    if (bytes_sent < 0) {
        perror("Error sending data to client");
        close(client_socket);
        return;
    }

    // Close the client socket
    close(client_socket);
}

// Main function
int main(int argc, char **argv) {
    // Create a server socket
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Error creating server socket");
        return 1;
    }

    // Set the server socket to be reusable
    int reuse_addr = 1;
    if (setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &reuse_addr, sizeof(int)) < 0) {
        perror("Error setting server socket to be reusable");
        close(server_socket);
        return 1;
    }

    // Bind the server socket to the port
    struct sockaddr_in server_address;
    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(PORT);
    if (bind(server_socket, (struct sockaddr *) &server_address, sizeof(server_address)) < 0) {
        perror("Error binding server socket to port");
        close(server_socket);
        return 1;
    }

    // Listen for incoming connections
    if (listen(server_socket, 5) < 0) {
        perror("Error listening for incoming connections");
        close(server_socket);
        return 1;
    }

    // Accept incoming connections
    while (1) {
        int client_socket = accept(server_socket, NULL, NULL);
        if (client_socket < 0) {
            perror("Error accepting incoming connection");
            continue;
        }

        // Handle the client connection in a separate thread
        pthread_t client_thread;
        pthread_create(&client_thread, NULL, (void *) handle_client, (void *) client_socket);
        pthread_detach(client_thread);
    }

    // Close the server socket
    close(server_socket);

    return 0;
}