//GPT-4o-mini DATASET v1.0 Category: Networking ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h> 
#include <arpa/inet.h> 

#define PORT 8080   // Define the port to listen on
#define BUFFER_SIZE 1024  // Define the size of the buffer

// Function to handle client connections
void handle_client(int new_socket) {
    char buffer[BUFFER_SIZE] = {0};
    int valread;

    // Read data from the client
    while ((valread = read(new_socket, buffer, BUFFER_SIZE)) > 0) {
        printf("Received: %s", buffer);  // Print received message
        send(new_socket, buffer, valread, 0);  // Echo the message back
        memset(buffer, 0, BUFFER_SIZE);  // Clear the buffer for the next read
    }
    
    if (valread < 0) {
        perror("Read error");
    }
    
    close(new_socket);  // Close the socket when done
}

// Main function
int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);

    // Creating socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket failed");
        exit(EXIT_FAILURE);
    }

    // Attaching socket to the port
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("Set socket options failed");
        exit(EXIT_FAILURE);
    }

    // Define the address for the socket
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY; // Listen on all available interfaces
    address.sin_port = htons(PORT);

    // Binding the socket to the address and port
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    // Start listening for incoming connections
    if (listen(server_fd, 3) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Echo server running on port %d\n", PORT);

    // Main loop to accept clients
    while (1) {
        // Accept a new connection and create a new socket
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            perror("Accept failed");
            exit(EXIT_FAILURE);
        }
        printf("Accepted a new connection\n");

        // Handle the client in a dedicated function
        handle_client(new_socket);
    }

    return 0;
}