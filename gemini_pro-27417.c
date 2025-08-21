//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define PORT 8080

// Function to handle client connections
void handle_client(int sockfd) {
    char buffer[1024];
    int n;

    // Receive message from client
    n = recv(sockfd, buffer, sizeof(buffer), 0);
    if (n < 0) {
        perror("Error receiving data from client");
        exit(1);
    }

    // Print message from client
    printf("Client: %s\n", buffer);

    // Send message to client
    n = send(sockfd, "Hello from server!", strlen("Hello from server!") + 1, 0);
    if (n < 0) {
        perror("Error sending data to client");
        exit(1);
    }

    // Close client socket
    close(sockfd);
}

// Main function
int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);

    // Create a server socket
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Error creating socket");
        exit(1);
    }

    // Set socket options
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        perror("Error setting socket options");
        exit(1);
    }

    // Set server address
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Bind socket to address
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for connections
    if (listen(server_fd, 3) < 0) {
        perror("Error listening for connections");
        exit(1);
    }

    // Accept connections
    while (1) {
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t *)&addrlen)) < 0) {
            perror("Error accepting connection");
            exit(1);
        }

        // Handle client connection
        handle_client(new_socket);
    }

    // Close server socket
    close(server_fd);

    return 0;
}