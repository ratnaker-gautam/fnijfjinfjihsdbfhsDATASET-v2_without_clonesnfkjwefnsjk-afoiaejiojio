//Code Llama-13B DATASET v1.0 Category: Client Server Application ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define MAX_BUF_SIZE 1024

int main(int argc, char *argv[]) {
    int sock_fd, new_sock_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    char buffer[MAX_BUF_SIZE];

    // Create socket
    sock_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (sock_fd == -1) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Bind socket
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;
    if (bind(sock_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sock_fd, 3) == -1) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d\n", PORT);

    while (1) {
        // Accept incoming connection
        new_sock_fd = accept(sock_fd, (struct sockaddr *)&client_addr, &client_len);
        if (new_sock_fd == -1) {
            perror("Accept failed");
            continue;
        }

        // Send and receive messages
        while (1) {
            // Receive message from client
            int n = read(new_sock_fd, buffer, MAX_BUF_SIZE);
            if (n < 0) {
                perror("Read failed");
                break;
            }

            // Print message
            printf("Received message: %s\n", buffer);

            // Send message back to client
            n = write(new_sock_fd, buffer, MAX_BUF_SIZE);
            if (n < 0) {
                perror("Write failed");
                break;
            }
        }

        // Close connection
        close(new_sock_fd);
    }

    return EXIT_SUCCESS;
}