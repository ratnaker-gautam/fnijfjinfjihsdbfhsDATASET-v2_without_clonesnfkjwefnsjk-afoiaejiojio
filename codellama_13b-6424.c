//Code Llama-13B DATASET v1.0 Category: Chat server ; Style: authentic
// C Chat Server Example Program
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define MAX_CLIENTS 10

int main(int argc, char *argv[]) {
    int sockfd, new_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t sin_size;
    char buffer[256];
    char message[256];
    int n;
    int i;

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(1);
    }

    // Initialize server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind server address
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sockfd, MAX_CLIENTS) == -1) {
        perror("listen");
        exit(1);
    }

    while (1) {
        // Accept incoming connections
        sin_size = sizeof(client_addr);
        new_fd = accept(sockfd, (struct sockaddr *)&client_addr, &sin_size);
        if (new_fd == -1) {
            perror("accept");
            exit(1);
        }

        // Read message from client
        n = read(new_fd, buffer, 255);
        if (n == -1) {
            perror("read");
            exit(1);
        }

        // Send message to all clients
        for (i = 0; i < MAX_CLIENTS; i++) {
            if (i != new_fd) {
                write(i, buffer, n);
            }
        }

        // Close connection
        close(new_fd);
    }

    return 0;
}