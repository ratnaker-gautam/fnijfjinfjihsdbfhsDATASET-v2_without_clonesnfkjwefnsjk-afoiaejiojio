//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// Define the port number for the server
#define PORT 8080

// Define the maximum size of the message that can be sent
#define MAX_MSG_SIZE 1024

// Define the Sherlock Holmes greeting
#define SHERLOCK_GREETING "Elementary, my dear Watson."

// Create a socket for the server
int create_server_socket() {
    int server_socket;

    // Create a socket for the server
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("socket");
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

    // Listen for connections on the socket
    if (listen(server_socket, 5) == -1) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    return server_socket;
}

// Handle a connection from a client
void handle_client(int client_socket) {
    char message[MAX_MSG_SIZE];

    // Receive the message from the client
    memset(message, 0, sizeof(message));
    if (recv(client_socket, message, MAX_MSG_SIZE, 0) == -1) {
        perror("recv");
        close(client_socket);
        return;
    }

    // Print the message from the client
    printf("Client: %s\n", message);

    // Send the Sherlock Holmes greeting to the client
    memset(message, 0, sizeof(message));
    strcpy(message, SHERLOCK_GREETING);

    if (send(client_socket, message, strlen(message), 0) == -1) {
        perror("send");
        close(client_socket);
        return;
    }

    // Close the client socket
    close(client_socket);
}

// Main function
int main() {
    // Create the server socket
    int server_socket = create_server_socket();

    // Loop forever, handling connections from clients
    while (1) {
        // Accept a connection from a client
        int client_socket = accept(server_socket, NULL, NULL);
        if (client_socket == -1) {
            perror("accept");
            continue;
        }

        // Handle the connection from the client
        handle_client(client_socket);
    }

    // Close the server socket
    close(server_socket);

    return 0;
}