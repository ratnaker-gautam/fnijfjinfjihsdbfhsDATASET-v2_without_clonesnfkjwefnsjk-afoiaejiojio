//GPT-4o-mini DATASET v1.0 Category: Networking ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_BUFFER 1024

// Function to set up the server
void setup_server(int *server_fd, struct sockaddr_in *address) {
    // Create socket file descriptor
    if ((*server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }
    
    // Set up the address struct
    address->sin_family = AF_INET; // IPv4
    address->sin_addr.s_addr = INADDR_ANY; // Bind to any address
    address->sin_port = htons(PORT); // Convert port number to network byte order

    // Bind the socket to the address
    if (bind(*server_fd, (struct sockaddr *)address, sizeof(*address)) < 0) {
        perror("bind failed");
        close(*server_fd);
        exit(EXIT_FAILURE);
    }

    // Start listening for incoming connections
    if (listen(*server_fd, 3) < 0) {
        perror("listen failed");
        close(*server_fd);
        exit(EXIT_FAILURE);
    }
}

// Function to handle client communication
void handle_client(int client_fd) {
    char buffer[MAX_BUFFER];
    int bytes_read;

    // Loop to handle client messages
    while ((bytes_read = read(client_fd, buffer, MAX_BUFFER)) > 0) {
        buffer[bytes_read] = '\0'; // Null terminate the received string
        printf("Client: %s", buffer); // Print received message
        
        // Echo back the received message
        send(client_fd, buffer, bytes_read, 0);
    }

    if (bytes_read < 0) {
        perror("read failed");
    }

    close(client_fd); // Close the client connection
}

int main() {
    int server_fd, client_fd;
    struct sockaddr_in address;
    socklen_t addr_len = sizeof(address);

    // Set up the server
    setup_server(&server_fd, &address);

    printf("Server is listening on port %d...\n", PORT);

    // Accept incoming connections
    while ((client_fd = accept(server_fd, (struct sockaddr *)&address, &addr_len)) >= 0) {
        printf("Accepted a new client.\n");
        handle_client(client_fd); // Handle client in echo loop
    }

    // If accept fails
    if (client_fd < 0) {
        perror("accept failed");
    }

    close(server_fd); // Close the server socket
    return 0;
}