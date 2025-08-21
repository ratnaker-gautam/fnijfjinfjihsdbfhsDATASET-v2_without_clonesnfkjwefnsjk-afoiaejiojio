//Code Llama-13B DATASET v1.0 Category: Chat server ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define MAX_MSG_SIZE 1024

int main() {
    int server_fd, client_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    char client_ip[INET_ADDRSTRLEN];
    char msg[MAX_MSG_SIZE];
    int i, num_clients = 0;

    // Create socket
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        perror("Failed to create socket");
        exit(1);
    }

    // Set server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind socket
    if (bind(server_fd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Failed to bind socket");
        exit(1);
    }

    // Listen for connections
    if (listen(server_fd, MAX_CLIENTS) < 0) {
        perror("Failed to listen for connections");
        exit(1);
    }

    printf("Chat server started on port %d\n", PORT);

    while (1) {
        // Accept incoming connection
        client_fd = accept(server_fd, (struct sockaddr*)&client_addr, &client_len);
        if (client_fd < 0) {
            perror("Failed to accept incoming connection");
            continue;
        }

        // Get client IP address
        inet_ntop(AF_INET, &client_addr.sin_addr, client_ip, INET_ADDRSTRLEN);
        printf("Client %s connected\n", client_ip);

        // Handle client connection
        while (1) {
            // Read message from client
            if (read(client_fd, msg, MAX_MSG_SIZE) < 0) {
                perror("Failed to read message from client");
                break;
            }

            // Send message to all clients
            for (i = 0; i < num_clients; i++) {
                if (client_fd != i) {
                    write(i, msg, strlen(msg));
                }
            }
        }

        // Close connection with client
        close(client_fd);
        printf("Client %s disconnected\n", client_ip);
    }

    // Close server socket
    close(server_fd);
    return 0;
}