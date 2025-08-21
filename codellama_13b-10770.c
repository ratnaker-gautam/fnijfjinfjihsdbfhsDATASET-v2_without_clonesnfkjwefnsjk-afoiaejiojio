//Code Llama-13B DATASET v1.0 Category: TCP/IP Programming ; Style: complex
// TCP/IP Programming Example Program
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

// Structure to store IP address and port number
struct sockaddr_in address;

int main() {
    // Create a socket
    int socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_fd < 0) {
        perror("Socket creation error");
        exit(EXIT_FAILURE);
    }

    // Initialize the address structure
    address.sin_family = AF_INET;
    address.sin_port = htons(8080);
    address.sin_addr.s_addr = INADDR_ANY;

    // Bind the socket to the address
    if (bind(socket_fd, (struct sockaddr*)&address, sizeof(address)) < 0) {
        perror("Binding error");
        exit(EXIT_FAILURE);
    }

    // Listen to the socket
    if (listen(socket_fd, 3) < 0) {
        perror("Listening error");
        exit(EXIT_FAILURE);
    }

    // Accept connections
    int client_fd;
    while (1) {
        client_fd = accept(socket_fd, NULL, NULL);
        if (client_fd < 0) {
            perror("Accept error");
            exit(EXIT_FAILURE);
        }

        // Read data from the client
        char buffer[256];
        int bytes_read = read(client_fd, buffer, 256);
        if (bytes_read < 0) {
            perror("Reading error");
            exit(EXIT_FAILURE);
        }

        // Write data to the client
        char response[] = "Hello, client!";
        int bytes_written = write(client_fd, response, strlen(response));
        if (bytes_written < 0) {
            perror("Writing error");
            exit(EXIT_FAILURE);
        }

        // Close the connection
        close(client_fd);
    }

    return 0;
}