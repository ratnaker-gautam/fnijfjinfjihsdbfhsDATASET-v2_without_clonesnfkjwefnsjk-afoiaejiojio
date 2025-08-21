//Code Llama-13B DATASET v1.0 Category: Chat server ; Style: genius
// Genius Chat Server Example Program

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>

// Server details
#define PORT 8080
#define MAX_CLIENTS 5
#define BUFFER_SIZE 1024

// Client details
struct client {
    int socket_fd;
    struct sockaddr_in address;
};

// Server functions
void handle_client(struct client client);
void broadcast_message(char *message, struct client *clients, int num_clients);

int main() {
    // Create socket
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == -1) {
        perror("Error creating socket");
        exit(1);
    }

    // Setup server address
    struct sockaddr_in server_address;
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(PORT);
    server_address.sin_addr.s_addr = INADDR_ANY;

    // Bind server to address
    if (bind(server_fd, (struct sockaddr *)&server_address, sizeof(server_address)) == -1) {
        perror("Error binding server to address");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(server_fd, MAX_CLIENTS) == -1) {
        perror("Error listening for incoming connections");
        exit(1);
    }

    // Accept incoming connections
    struct client clients[MAX_CLIENTS];
    int num_clients = 0;
    while (num_clients < MAX_CLIENTS) {
        struct sockaddr_in client_address;
        socklen_t client_address_len = sizeof(client_address);
        clients[num_clients].socket_fd = accept(server_fd, (struct sockaddr *)&client_address, &client_address_len);
        if (clients[num_clients].socket_fd == -1) {
            perror("Error accepting incoming connection");
            exit(1);
        }
        clients[num_clients].address = client_address;
        num_clients++;
    }

    // Handle incoming messages from clients
    char message[BUFFER_SIZE];
    while (1) {
        // Receive message from client
        int client_index = 0;
        if (recv(clients[client_index].socket_fd, message, BUFFER_SIZE, 0) == -1) {
            perror("Error receiving message from client");
            exit(1);
        }

        // Handle message from client
        handle_client(clients[client_index]);

        // Broadcast message to all clients
        broadcast_message(message, clients, num_clients);
    }

    // Close socket
    close(server_fd);

    return 0;
}

void handle_client(struct client client) {
    // Print client details
    printf("Client connected from %s:%d\n", inet_ntoa(client.address.sin_addr), ntohs(client.address.sin_port));

    // Handle incoming message from client
    char message[BUFFER_SIZE];
    if (recv(client.socket_fd, message, BUFFER_SIZE, 0) == -1) {
        perror("Error receiving message from client");
        exit(1);
    }

    // Print message from client
    printf("Client sent message: %s\n", message);
}

void broadcast_message(char *message, struct client *clients, int num_clients) {
    // Broadcast message to all clients
    for (int i = 0; i < num_clients; i++) {
        if (send(clients[i].socket_fd, message, strlen(message), 0) == -1) {
            perror("Error sending message to client");
            exit(1);
        }
    }
}