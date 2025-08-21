//Code Llama-13B DATASET v1.0 Category: TCP/IP Programming ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define MAX_BUFFER 1024

int main() {
    int server_fd, client_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    char buffer[MAX_BUFFER];

    // Create a socket
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        perror("socket() failed");
        exit(EXIT_FAILURE);
    }

    // Set server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind socket to port
    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind() failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(server_fd, MAX_CLIENTS) < 0) {
        perror("listen() failed");
        exit(EXIT_FAILURE);
    }

    printf("Server started on port %d\n", PORT);

    while (1) {
        // Accept incoming connection
        client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &client_len);
        if (client_fd < 0) {
            perror("accept() failed");
            exit(EXIT_FAILURE);
        }

        // Read data from client
        memset(buffer, 0, MAX_BUFFER);
        if (read(client_fd, buffer, MAX_BUFFER) < 0) {
            perror("read() failed");
            exit(EXIT_FAILURE);
        }

        // Print received data
        printf("Received data: %s\n", buffer);

        // Send data to client
        memset(buffer, 0, MAX_BUFFER);
        strcpy(buffer, "Hello, client!\n");
        if (write(client_fd, buffer, strlen(buffer)) < 0) {
            perror("write() failed");
            exit(EXIT_FAILURE);
        }

        // Close connection
        close(client_fd);
    }

    return 0;
}