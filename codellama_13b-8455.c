//Code Llama-13B DATASET v1.0 Category: Socket programming ; Style: creative
/*
 *  Socket Programming Example
 *  Created by [Your Name]
 *  Date: [Current Date]
 *
 *  This program creates a client and server socket connection
 *  and sends a message from the client to the server.
 */

#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int main() {
    // Create a socket
    int server_fd, client_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);

    // Create a socket
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == 0) {
        perror("socket failed");
        exit(1);
    }

    // Set address and port
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket
    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(server_fd, 3) < 0) {
        perror("listen failed");
        exit(1);
    }

    // Accept incoming connections
    client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &client_len);
    if (client_fd < 0) {
        perror("accept failed");
        exit(1);
    }

    // Receive message from the client
    char buffer[BUFFER_SIZE];
    recv(client_fd, buffer, BUFFER_SIZE, 0);

    // Send message to the client
    send(client_fd, "Hello, client!", 13, 0);

    // Close the socket
    close(client_fd);
    close(server_fd);

    return 0;
}