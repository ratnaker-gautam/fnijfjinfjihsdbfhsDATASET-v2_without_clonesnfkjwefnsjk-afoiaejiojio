//Code Llama-13B DATASET v1.0 Category: Client Server Application ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <netinet/in.h>

#define MAX_CLIENTS 10
#define MAX_MSG_SIZE 1024

int main() {
    int server_fd, client_fd, bytes_read, bytes_written;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    char message[MAX_MSG_SIZE];

    // Create a socket for the server
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == 0) {
        perror("Failed to create socket");
        exit(1);
    }

    // Set the port and IP for the server
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);

    // Bind the socket to the IP and port
    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Failed to bind");
        exit(1);
    }

    // Listen for incoming connections
    listen(server_fd, MAX_CLIENTS);

    printf("Server listening on port %d...\n", server_addr.sin_port);

    while (1) {
        // Accept an incoming connection
        client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &client_len);
        if (client_fd < 0) {
            perror("Failed to accept");
            exit(1);
        }

        printf("Client connected with IP %s and port %d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        // Receive the message from the client
        bytes_read = recv(client_fd, message, MAX_MSG_SIZE, 0);
        if (bytes_read < 0) {
            perror("Failed to receive message");
            exit(1);
        }

        printf("Received message: %s\n", message);

        // Echo the message back to the client
        bytes_written = send(client_fd, message, bytes_read, 0);
        if (bytes_written < 0) {
            perror("Failed to send message");
            exit(1);
        }

        // Close the connection
        close(client_fd);
    }

    return 0;
}