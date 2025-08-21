//Falcon2-11B DATASET v1.0 Category: Network Topology Mapper ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX_CLIENTS 5
#define PORT 1234

int main(int argc, char *argv[]) {
    // Create a server socket
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("Failed to create socket");
        return 1;
    }

    // Set socket options
    int yes = 1;
    setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(int));

    // Create a server address structure
    struct sockaddr_in server_address;
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(PORT);

    // Bind the socket to the address
    if (bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
        perror("Failed to bind socket");
        return 1;
    }

    // Listen for incoming connections
    int backlog = MAX_CLIENTS;
    if (listen(server_socket, backlog) < 0) {
        perror("Failed to listen for connections");
        return 1;
    }

    while (1) {
        // Accept a new connection
        struct sockaddr_in client_address;
        socklen_t client_address_length = sizeof(client_address);
        int client_socket = accept(server_socket, (struct sockaddr *)&client_address, &client_address_length);
        if (client_socket < 0) {
            perror("Failed to accept connection");
            return 1;
        }

        // Create a message to send to all connected clients
        char message[256];
        sprintf(message, "Welcome to the network topology mapper!");

        // Send the message to all connected clients
        for (int i = 0; i < MAX_CLIENTS; i++) {
            int connected_socket = i? client_socket : server_socket;
            send(connected_socket, message, sizeof(message), 0);
        }

        // Close the client socket
        close(client_socket);
    }

    close(server_socket);
    return 0;
}