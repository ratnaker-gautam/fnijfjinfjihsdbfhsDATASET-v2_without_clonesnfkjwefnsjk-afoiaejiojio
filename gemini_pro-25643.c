//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>
#include <unistd.h>

// Define the maximum number of clients that can connect to the server
#define MAX_CLIENTS 10

// Define the port number that the server will listen on
#define PORT 8080

// Create a socket descriptor
int socket_descriptor;

// Create an array of client sockets
int client_sockets[MAX_CLIENTS];

// Create a buffer for receiving data from clients
char buffer[1024];

// Main function
int main() {
    // Create a socket
    socket_descriptor = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_descriptor == -1) {
        perror("Error creating socket");
        exit(1);
    }

    // Set the socket options
    int opt = 1;
    if (setsockopt(socket_descriptor, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt)) == -1) {
        perror("Error setting socket options");
        exit(1);
    }

    // Bind the socket to the port
    struct sockaddr_in server_address;
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(PORT);
    if (bind(socket_descriptor, (struct sockaddr *)&server_address, sizeof(server_address)) == -1) {
        perror("Error binding socket to port");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(socket_descriptor, MAX_CLIENTS) == -1) {
        perror("Error listening for incoming connections");
        exit(1);
    }

    // Accept incoming connections
    int client_socket;
    struct sockaddr_in client_address;
    socklen_t client_address_length = sizeof(client_address);
    while ((client_socket = accept(socket_descriptor, (struct sockaddr *)&client_address, &client_address_length)) != -1) {
        // Add the client socket to the array of client sockets
        for (int i = 0; i < MAX_CLIENTS; i++) {
            if (client_sockets[i] == 0) {
                client_sockets[i] = client_socket;
                break;
            }
        }

        // Send a welcome message to the client
        const char *welcome_message = "Welcome to the server!\n";
        if (send(client_socket, welcome_message, strlen(welcome_message), 0) == -1) {
            perror("Error sending welcome message");
            close(client_socket);
            continue;
        }
    }

    // Close the socket
    close(socket_descriptor);

    return 0;
}