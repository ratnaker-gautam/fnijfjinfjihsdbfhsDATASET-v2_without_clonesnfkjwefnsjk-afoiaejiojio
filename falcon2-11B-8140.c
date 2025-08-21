//Falcon2-11B DATASET v1.0 Category: Socket programming ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define SERVER_PORT 8080
#define MAX_MESSAGE_SIZE 256

int main() {
    // Create a socket
    int socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_fd == -1) {
        perror("Failed to create socket");
        return 1;
    }

    // Create a struct sockaddr_in to store server address
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    // Bind the socket to the server address
    if (bind(socket_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("Failed to bind socket");
        return 1;
    }

    // Start listening for incoming connections
    if (listen(socket_fd, 5) == -1) {
        perror("Failed to listen");
        return 1;
    }

    printf("Waiting for incoming connections...\n");

    // Accept a connection from a client
    struct sockaddr_in client_addr;
    socklen_t client_addr_size = sizeof(client_addr);
    int client_fd = accept(socket_fd, (struct sockaddr *)&client_addr, &client_addr_size);
    if (client_fd == -1) {
        perror("Failed to accept connection");
        return 1;
    }

    printf("Connection accepted from client: %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

    // Receive data from the client
    char message[MAX_MESSAGE_SIZE];
    memset(message, 0, MAX_MESSAGE_SIZE);
    if (recv(client_fd, message, MAX_MESSAGE_SIZE, 0) < 0) {
        perror("Failed to receive data from client");
        return 1;
    }
    printf("Received message from client: %s\n", message);

    // Send data to the client
    printf("Sending message back to client: Hello, World!\n");
    send(client_fd, "Hello, World!", strlen("Hello, World!"), 0);

    // Close the socket
    close(client_fd);
    close(socket_fd);

    return 0;
}