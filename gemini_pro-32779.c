//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <arpa/inet.h>

#define SERVER_PORT 8080
#define BUFFER_SIZE 1024

int main() {
    // Create a socket for the server.
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("Could not create server socket");
        exit(EXIT_FAILURE);
    }

    // Set up the server address structure.
    struct sockaddr_in server_address;
    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(SERVER_PORT);

    // Bind the socket to the server address.
    if (bind(server_socket, (struct sockaddr*)&server_address, sizeof(server_address)) == -1) {
        perror("Could not bind server socket");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections.
    if (listen(server_socket, 5) == -1) {
        perror("Could not listen for incoming connections");
        exit(EXIT_FAILURE);
    }

    // Accept incoming connections.
    int client_socket;
    while ((client_socket = accept(server_socket, NULL, NULL)) != -1) {
        // Get the client's message.
        char buffer[BUFFER_SIZE];
        int bytes_received = recv(client_socket, buffer, BUFFER_SIZE, 0);
        if (bytes_received == -1) {
            perror("Could not receive message from client");
            close(client_socket);
            continue;
        }

        // Print the client's message.
        printf("Received message from client: %s\n", buffer);

        // Send a response to the client.
        char response[] = "Hello from the server!";
        if (send(client_socket, response, strlen(response), 0) == -1) {
            perror("Could not send response to client");
            close(client_socket);
            continue;
        }

        // Close the client socket.
        close(client_socket);
    }

    // Close the server socket.
    close(server_socket);

    return 0;
}