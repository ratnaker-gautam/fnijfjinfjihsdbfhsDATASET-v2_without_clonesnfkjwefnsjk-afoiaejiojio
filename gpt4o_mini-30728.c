//GPT-4o-mini DATASET v1.0 Category: Chat server ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

void broadcast_message(int sender_socket, const char *message, int clients[], int num_clients) {
    for (int i = 0; i < num_clients; i++) {
        if (clients[i] != sender_socket && clients[i] > 0) {
            send(clients[i], message, strlen(message), 0);
        }
    }
}

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    
    // Array to store client sockets
    int clients[MAX_CLIENTS] = {0};

    // Create socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket failed");
        exit(EXIT_FAILURE);
    }

    // Bind the socket to the port
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }
    
    // Start listening for clients
    if (listen(server_fd, 3) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }
    
    printf("Chat server started on port %d\n", PORT);

    // Main server loop
    while (1) {
        // Wait for a client connection
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t *)&addrlen)) < 0) {
            perror("Accept failed");
            exit(EXIT_FAILURE);
        }
        
        // Add new client to array
        for (int i = 0; i < MAX_CLIENTS; i++) {
            if (clients[i] == 0) {
                clients[i] = new_socket;
                printf("New client connected: socket %d\n", new_socket);
                break;
            }
        }

        // Loop to receive messages from clients
        while (1) {
            char buffer[BUFFER_SIZE] = {0};
            int valread = read(new_socket, buffer, BUFFER_SIZE);
            
            if (valread == 0) { // Client disconnected
                printf("Client disconnected: socket %d\n", new_socket);
                close(new_socket);
                for (int i = 0; i < MAX_CLIENTS; i++) {
                    if (clients[i] == new_socket) {
                        clients[i] = 0; // Remove client from array
                        break;
                    }
                }
                break;
            } else if (valread < 0) {
                perror("Read failed");
                break;
            } else {
                // Null-terminate the received message
                buffer[valread] = '\0';
                printf("Message from client (socket %d): %s\n", new_socket, buffer);

                // Broadcast the message to other clients
                char message[BUFFER_SIZE + 50];
                sprintf(message, "Client (socket %d): %s", new_socket, buffer);
                broadcast_message(new_socket, message, clients, MAX_CLIENTS);
            }
        }
    }

    // Close server socket
    close(server_fd);
    return 0;
}