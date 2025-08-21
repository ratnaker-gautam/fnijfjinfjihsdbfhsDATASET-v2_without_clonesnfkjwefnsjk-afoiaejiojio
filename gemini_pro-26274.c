//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_BUFFER_SIZE 1024

int main() {
    int socket_fd; // The socket descriptor.
    struct sockaddr_in server_address; // The server's address.
    char buffer[MAX_BUFFER_SIZE]; // The buffer to store the received data.
    int bytes_received; // The number of bytes received.

    // Create a socket.
    if ((socket_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Error creating socket");
        exit(EXIT_FAILURE);
    }

    // Set the server's address.
    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(PORT);
    server_address.sin_addr.s_addr = INADDR_ANY;

    // Connect to the server.
    if (connect(socket_fd, (struct sockaddr *) &server_address, sizeof(server_address)) < 0) {
        perror("Error connecting to server");
        exit(EXIT_FAILURE);
    }

    // Send a message to the server.
    const char *message = "Hello, world!\n";
    if (send(socket_fd, message, strlen(message), 0) < 0) {
        perror("Error sending message");
        exit(EXIT_FAILURE);
    }

    // Receive a message from the server.
    if ((bytes_received = recv(socket_fd, buffer, MAX_BUFFER_SIZE, 0)) < 0) {
        perror("Error receiving message");
        exit(EXIT_FAILURE);
    }

    // Print the received message.
    printf("Received message: %s", buffer);

    // Close the socket.
    close(socket_fd);

    return 0;
}