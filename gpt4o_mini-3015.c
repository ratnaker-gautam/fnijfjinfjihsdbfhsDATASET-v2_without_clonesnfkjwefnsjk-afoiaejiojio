//GPT-4o-mini DATASET v1.0 Category: Chat server ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8080
#define MAX_CLIENTS 100
#define BUFFER_SIZE 1024

// Structure for client information
typedef struct {
    int socket;
    struct sockaddr address;
    int addr_len;
} client_t;

client_t *clients[MAX_CLIENTS];

// Function to handle client communication
void *handle_client(void *ptr) {
    char buffer[BUFFER_SIZE];
    client_t *client = (client_t *)ptr;
    int receive;

    while ((receive = recv(client->socket, buffer, sizeof(buffer), 0)) > 0) {
        buffer[receive] = '\0'; // Null-terminate the string
        printf("Client %d: %s\n", client->socket, buffer);

        // Broadcast message to all clients
        for (int i = 0; i < MAX_CLIENTS; i++) {
            if (clients[i] && clients[i]->socket != client->socket) {
                send(clients[i]->socket, buffer, strlen(buffer), 0);
            }
        }
    }

    // Remove client from array and close socket
    close(client->socket);
    free(client);
    return NULL;
}

// Function to accept incoming connections
void *accept_connections(int server_socket) {
    while (1) {
        client_t *client = (client_t *)malloc(sizeof(client_t));
        client->addr_len = sizeof(client->address);
        client->socket = accept(server_socket, &client->address, (socklen_t *)&client->addr_len);

        // Add client to the list and create a new thread for each client
        for (int i = 0; i < MAX_CLIENTS; i++) {
            if (clients[i] == NULL) {
                clients[i] = client;
                pthread_t thread;
                pthread_create(&thread, NULL, handle_client, (void *)client);
                break;
            }
        }
    }
}

int main() {
    int server_socket, opt = 1;
    struct sockaddr_in server_addr;

    // Create socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Allow socket to be reused
    if (setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("Setsockopt failed");
        exit(EXIT_FAILURE);
    }

    // Define server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    // Start listening for incoming connections
    if (listen(server_socket, 3) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Chat server started on port %d\n", PORT);

    // Initialize client array to NULL
    for (int i = 0; i < MAX_CLIENTS; i++) {
        clients[i] = NULL;
    }

    // Accept connections in a new thread
    accept_connections(server_socket);

    close(server_socket);
    return 0;
}