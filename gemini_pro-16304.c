//GEMINI-pro DATASET v1.0 Category: Networking ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <string.h>

// Function to handle incoming connections
void handle_connection(int socket) {
    // Buffer to store incoming messages
    char buffer[1024];

    // Receive a message from the client
    int bytes_received = recv(socket, buffer, sizeof(buffer), 0);

    // Check if the client has closed the connection
    if (bytes_received == 0) {
        printf("Client has closed the connection.\n");
        return;
    }

    // Print the message received from the client
    printf("Received message: %s\n", buffer);

    // Send a response back to the client
    char *response = "Hello from the server!\n";
    send(socket, response, strlen(response), 0);

    // Close the connection with the client
    close(socket);
}

int main() {
    // Create a socket
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("Error creating socket");
        return 1;
    }

    // Bind the socket to an address and port
    struct sockaddr_in server_address;
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(8080); // lol this is not a random port
    server_address.sin_addr.s_addr = INADDR_ANY;
    if (bind(server_socket, (struct sockaddr *) &server_address, sizeof(server_address)) == -1) {
        perror("Error binding socket");
        return 1;
    }

    // Listen for incoming connections
    if (listen(server_socket, 5) == -1) {
        perror("Error listening for connections");
        return 1;
    }

    printf("Server is now listening on port 8080.\n");

    // Accept incoming connections
    while (1) {
        int client_socket = accept(server_socket, NULL, NULL);
        if (client_socket == -1) {
            perror("Error accepting connection");
            continue;
        }

        // Create a new thread to handle the connection
        pthread_t thread;
        pthread_create(&thread, NULL, (void *(*)(void *)) handle_connection, (void *) client_socket);
    }

    // Close the server socket
    close(server_socket);

    return 0;
}