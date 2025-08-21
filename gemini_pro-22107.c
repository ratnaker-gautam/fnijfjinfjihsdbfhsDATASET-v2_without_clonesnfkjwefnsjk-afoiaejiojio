//GEMINI-pro DATASET v1.0 Category: Game ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 5555
#define MAX_CLIENTS 10

int main() {
    int server_fd, client_fd[MAX_CLIENTS];
    struct sockaddr_in server_addr, client_addr[MAX_CLIENTS];
    int client_len[MAX_CLIENTS];

    // Create the server socket
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        perror("socket");
        return 1;
    }

    // Set the server address and port
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    // Bind the server socket to the address and port
    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind");
        return 1;
    }

    // Listen for incoming connections
    if (listen(server_fd, MAX_CLIENTS) < 0) {
        perror("listen");
        return 1;
    }

    // Accept incoming connections
    for (int i = 0; i < MAX_CLIENTS; i++) {
        client_len[i] = sizeof(client_addr[i]);
        client_fd[i] = accept(server_fd, (struct sockaddr *)&client_addr[i], &client_len[i]);
        if (client_fd[i] < 0) {
            perror("accept");
            return 1;
        }
    }

    // Start the game loop
    while (1) {
        // Send a message to all clients
        for (int i = 0; i < MAX_CLIENTS; i++) {
            if (send(client_fd[i], "Hello!", 6, 0) < 0) {
                perror("send");
                return 1;
            }
        }

        // Receive messages from all clients
        for (int i = 0; i < MAX_CLIENTS; i++) {
            char buf[256];
            if (recv(client_fd[i], buf, sizeof(buf), 0) < 0) {
                perror("recv");
                return 1;
            }
            printf("Client %d: %s\n", i, buf);
        }
    }

    // Close all connections
    for (int i = 0; i < MAX_CLIENTS; i++) {
        close(client_fd[i]);
    }

    // Close the server socket
    close(server_fd);

    return 0;
}