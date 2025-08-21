//Code Llama-13B DATASET v1.0 Category: Chat server ; Style: visionary
/*
 * C Chat Server Example Program
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define BUF_SIZE 1024
#define MAX_CLIENTS 100

int main() {
    int server_fd, client_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    char buffer[BUF_SIZE];

    // Create a socket for the server
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == -1) {
        perror("socket");
        exit(1);
    }

    // Set up the server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);

    // Bind the server socket to the address and port
    if (bind(server_fd, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(server_fd, MAX_CLIENTS) == -1) {
        perror("listen");
        exit(1);
    }

    printf("Server started on port 8080\n");

    while (1) {
        // Accept an incoming connection
        client_fd = accept(server_fd, (struct sockaddr*)&client_addr, &client_len);
        if (client_fd == -1) {
            perror("accept");
            exit(1);
        }

        // Print the client's address and port number
        printf("Client connected from %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        // Read data from the client
        memset(buffer, 0, BUF_SIZE);
        if (read(client_fd, buffer, BUF_SIZE) == -1) {
            perror("read");
            exit(1);
        }

        // Print the received data
        printf("Received data from client: %s\n", buffer);

        // Write data back to the client
        memset(buffer, 0, BUF_SIZE);
        sprintf(buffer, "Hello, client! You said: %s", buffer);
        if (write(client_fd, buffer, BUF_SIZE) == -1) {
            perror("write");
            exit(1);
        }

        // Close the client connection
        if (close(client_fd) == -1) {
            perror("close");
            exit(1);
        }
    }

    // Close the server socket
    if (close(server_fd) == -1) {
        perror("close");
        exit(1);
    }

    return 0;
}