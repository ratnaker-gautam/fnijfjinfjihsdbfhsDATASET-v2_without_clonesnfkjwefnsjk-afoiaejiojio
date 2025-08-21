//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

void error(char *msg) {
    perror(msg);
    exit(1);
}

int main() {
    // Create a socket for the server
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        error("Error creating server socket");
    }

    // Set up the server address
    struct sockaddr_in server_address;
    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(PORT);
    server_address.sin_addr.s_addr = INADDR_ANY;

    // Bind the socket to the server address
    if (bind(server_socket, (struct sockaddr *) &server_address, sizeof(server_address)) < 0) {
        error("Error binding server socket");
    }

    // Listen for incoming connections
    if (listen(server_socket, 5) < 0) {
        error("Error listening for incoming connections");
    }

    // Accept an incoming connection
    int client_socket = accept(server_socket, NULL, NULL);
    if (client_socket < 0) {
        error("Error accepting incoming connection");
    }

    // Read the message from the client
    char buffer[256];
    memset(buffer, 0, sizeof(buffer));
    if (read(client_socket, buffer, sizeof(buffer)) < 0) {
        error("Error reading from client socket");
    }

    // Print the message from the client
    printf("Message from client: %s\n", buffer);

    // Send a message back to the client
    char *message = "Hello from the server!";
    if (write(client_socket, message, strlen(message)) < 0) {
        error("Error writing to client socket");
    }

    // Close the client socket
    close(client_socket);

    // Close the server socket
    close(server_socket);

    return 0;
}