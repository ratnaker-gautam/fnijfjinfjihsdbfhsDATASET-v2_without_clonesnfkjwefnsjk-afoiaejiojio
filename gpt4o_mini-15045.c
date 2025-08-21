//GPT-4o-mini DATASET v1.0 Category: Socket programming ; Style: distributed
// server.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

void broadcast_message(char *message, int sender_client, int clients[], int client_count) {
    for (int i = 0; i < client_count; i++) {
        if (clients[i] != sender_client) {
            send(clients[i], message, strlen(message), 0);
        }
    }
}

int main() {
    int server_fd, new_socket, clients[MAX_CLIENTS], client_count = 0;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    char buffer[BUFFER_SIZE];

    // Create socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket failed");
        exit(EXIT_FAILURE);
    }

    // Attach socket to the port
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Bind the socket to the address
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    // Start listening for incoming connections
    if (listen(server_fd, 3) < 0) {
        perror("Listen");
        exit(EXIT_FAILURE);
    }

    printf("Chat Server started. Waiting for clients to connect...\n");

    while (1) {
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) >= 0) {
            if (client_count < MAX_CLIENTS) {
                clients[client_count++] = new_socket;
                printf("New client connected. Total clients: %d\n", client_count);

                // Receive and broadcast messages from the new client in a loop
                while (1) {
                    int valread = read(new_socket, buffer, BUFFER_SIZE);
                    if (valread <= 0) {
                        // Client disconnected
                        printf("Client disconnected. Total clients: %d\n", --client_count);
                        close(new_socket);
                        break;
                    }
                    buffer[valread] = '\0';
                    printf("Received: %s", buffer);
                    broadcast_message(buffer, new_socket, clients, client_count);
                }
            } else {
                printf("Max clients connected. Refusing connection.\n");
                close(new_socket);
            }
        }
    }

    return 0;
}