//Code Llama-13B DATASET v1.0 Category: Network Topology Mapper ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX_CLIENTS 100

// Struct for storing client information
struct client {
    char name[32];
    int socket_fd;
};

int main(int argc, char *argv[]) {
    int sock_fd, new_sock_fd;
    struct sockaddr_in server_addr, client_addr;
    struct client clients[MAX_CLIENTS];
    socklen_t client_addr_len;
    char buffer[1024];
    int i, num_clients;

    // Create the socket
    sock_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (sock_fd < 0) {
        perror("socket() failed");
        exit(1);
    }

    // Set up the server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(12345);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    // Bind the socket to the address
    if (bind(sock_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind() failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock_fd, 3) < 0) {
        perror("listen() failed");
        exit(1);
    }

    // Accept incoming connections
    while (1) {
        client_addr_len = sizeof(client_addr);
        new_sock_fd = accept(sock_fd, (struct sockaddr *)&client_addr, &client_addr_len);
        if (new_sock_fd < 0) {
            perror("accept() failed");
            exit(1);
        }

        // Add the new client to the array
        for (i = 0; i < MAX_CLIENTS; i++) {
            if (clients[i].socket_fd == 0) {
                clients[i].socket_fd = new_sock_fd;
                break;
            }
        }

        // Read from the client
        read(new_sock_fd, buffer, 1024);

        // Print the client's name and message
        printf("Client %s: %s\n", clients[i].name, buffer);

        // Send a message to all clients
        for (i = 0; i < MAX_CLIENTS; i++) {
            if (clients[i].socket_fd > 0) {
                send(clients[i].socket_fd, "Hello from the server!", 23, 0);
            }
        }
    }

    return 0;
}