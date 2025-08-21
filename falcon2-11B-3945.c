//Falcon2-11B DATASET v1.0 Category: Chat server ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <string.h>
#include <arpa/inet.h>
#include <netdb.h>

// Server socket descriptor
int server_fd;

// Maximum number of clients that can be connected to the server
#define MAX_CONNECTIONS 5

// Function to handle connections from clients
void handle_client(int client_fd) {
    // Receive message from client
    char buffer[1024];
    memset(buffer, '\0', sizeof(buffer));
    ssize_t bytes_read = recv(client_fd, buffer, sizeof(buffer), 0);
    if (bytes_read <= 0) {
        printf("Client disconnected.\n");
        close(client_fd);
    } else {
        printf("Received message from client: %s\n", buffer);
        // Send message back to client
        send(client_fd, buffer, bytes_read, 0);
    }
}

// Function to accept and handle new client connections
void accept_client() {
    struct sockaddr_in client_addr;
    socklen_t client_addr_len = sizeof(client_addr);

    // Accept connection from client
    int client_fd = accept(server_fd, (struct sockaddr*)&client_addr, &client_addr_len);
    if (client_fd == -1) {
        perror("accept");
        exit(EXIT_FAILURE);
    }

    // Handle client connection
    handle_client(client_fd);
}

// Main function
int main() {
    // Create server socket
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Set up server socket address
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);

    // Bind server socket to server address
    if (bind(server_fd, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    // Listen for client connections
    if (listen(server_fd, MAX_CONNECTIONS) == -1) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    // Accept and handle client connections in a loop
    while (1) {
        accept_client();
    }

    close(server_fd);
    return 0;
}