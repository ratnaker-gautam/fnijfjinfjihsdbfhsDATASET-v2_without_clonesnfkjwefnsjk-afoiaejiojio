//Falcon-180B DATASET v1.0 Category: Simple Web Server ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define SERVER_PORT 8080
#define BUFFER_SIZE 1024

// Function to handle client requests
void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    memset(buffer, 0, BUFFER_SIZE);

    // Receive request from client
    int bytes_received = recv(client_socket, buffer, BUFFER_SIZE, 0);
    if (bytes_received <= 0) {
        printf("Client disconnected\n");
        close(client_socket);
        return;
    }

    // Send response to client
    send(client_socket, buffer, strlen(buffer), 0);

    // Close client socket
    close(client_socket);
}

// Main function to start the web server
int main() {
    int server_socket;
    struct sockaddr_in server_addr;

    // Create socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        printf("Could not create socket\n");
        exit(1);
    }

    // Set server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    // Bind socket to address
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        printf("Could not bind socket\n");
        close(server_socket);
        exit(1);
    }

    // Listen for client connections
    if (listen(server_socket, 5) < 0) {
        printf("Could not listen on socket\n");
        close(server_socket);
        exit(1);
    }

    printf("Server started on port %d\n", SERVER_PORT);

    // Accept client connections
    while (1) {
        int client_socket;
        socklen_t client_addr_size;

        // Accept client connection
        if ((client_socket = accept(server_socket, (struct sockaddr *)&server_addr, &client_addr_size)) < 0) {
            printf("Could not accept client connection\n");
            close(server_socket);
            exit(1);
        }

        // Handle client request
        handle_client(client_socket);
    }

    return 0;
}