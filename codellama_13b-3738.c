//Code Llama-13B DATASET v1.0 Category: Client Server Application ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define BUF_SIZE 1024

int main() {
    int sock_fd, new_sock_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    char buffer[BUF_SIZE];

    // Create socket
    sock_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (sock_fd == -1) {
        perror("socket");
        exit(1);
    }

    // Set server address and port
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind socket to port
    if (bind(sock_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock_fd, 3) == -1) {
        perror("listen");
        exit(1);
    }

    printf("Server started on port %d\n", PORT);

    while (1) {
        // Accept incoming connection
        new_sock_fd = accept(sock_fd, (struct sockaddr *)&client_addr, &client_len);
        if (new_sock_fd == -1) {
            perror("accept");
            exit(1);
        }

        // Handle incoming connection
        while (1) {
            // Read data from client
            int bytes_read = read(new_sock_fd, buffer, BUF_SIZE);
            if (bytes_read == -1) {
                perror("read");
                exit(1);
            }

            // Check for end of transmission
            if (bytes_read == 0) {
                break;
            }

            // Print data received
            printf("Received: %s\n", buffer);

            // Send data back to client
            int bytes_sent = write(new_sock_fd, buffer, bytes_read);
            if (bytes_sent == -1) {
                perror("write");
                exit(1);
            }
        }

        // Close connection
        close(new_sock_fd);
    }

    return 0;
}