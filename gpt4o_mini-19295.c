//GPT-4o-mini DATASET v1.0 Category: Networking ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void handle_connection(int new_socket);
void echo_message(int new_socket, char *buffer);

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    
    // Create socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Forcefully attaching socket to the port 8080
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("Set socket options failed");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Bind the socket to the specified port
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    // Start listening for client connections
    if (listen(server_fd, 3) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Server is listening on port %d...\n", PORT);

    while (1) {
        // Accept a new connection
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            perror("Accept failed");
            continue; // Continue on accept failure
        }

        printf("New connection accepted.\n");

        // Handle the incoming connection
        handle_connection(new_socket);

        // Close the socket after finishing
        close(new_socket);
        printf("Connection closed.\n");
    }

    return 0;
}

void handle_connection(int new_socket) {
    char buffer[BUFFER_SIZE] = {0};
    int bytes_read;

    // Read data from the socket
    bytes_read = read(new_socket, buffer, BUFFER_SIZE);
    if (bytes_read < 0) {
        perror("Read error");
        return;
    }

    printf("Received message: %s\n", buffer);

    // Echo the message back to the client
    echo_message(new_socket, buffer);
}

void echo_message(int new_socket, char *buffer) {
    printf("Echoing back the message...\n");

    // Send the same data back to the client
    send(new_socket, buffer, strlen(buffer), 0);
    printf("Message echoed successfully.\n");
}