//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define MAX_CLIENTS 10
#define BUFFER_SIZE 256

typedef struct {
    int socket;
    char name[32];
} client_t;

client_t clients[MAX_CLIENTS];

int main() {
    int server_socket, client_socket, addr_len;
    struct sockaddr_in server_addr, client_addr;
    char buffer[BUFFER_SIZE];
    int i, j;

    // Create a server socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("socket");
        exit(1);
    }

    // Set server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);

    // Bind the socket to the server address
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(server_socket, MAX_CLIENTS) == -1) {
        perror("listen");
        exit(1);
    }

    // Main server loop
    while (1) {
        // Accept incoming connections
        addr_len = sizeof(client_addr);
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addr_len);
        if (client_socket == -1) {
            perror("accept");
            continue;
        }

        // Find an empty slot for the new client
        for (i = 0; i < MAX_CLIENTS; i++) {
            if (clients[i].socket == 0) {
                clients[i].socket = client_socket;
                strcpy(clients[i].name, "");
                break;
            }
        }

        // Send a welcome message to the new client
        sprintf(buffer, "Welcome to the chat server!\n");
        send(client_socket, buffer, strlen(buffer), 0);

        // Broadcast the new client's arrival to all other clients
        sprintf(buffer, "%s has joined the chat.\n", clients[i].name);
        for (j = 0; j < MAX_CLIENTS; j++) {
            if (clients[j].socket != 0 && clients[j].socket != client_socket) {
                send(clients[j].socket, buffer, strlen(buffer), 0);
            }
        }

        // Receive and handle messages from the new client
        while (1) {
            memset(buffer, 0, BUFFER_SIZE);
            recv(client_socket, buffer, BUFFER_SIZE, 0);

            // Check if the client has disconnected
            if (strlen(buffer) == 0) {
                break;
            }

            // Handle the message
            if (strncmp(buffer, "/name ", 6) == 0) {
                // Set the client's name
                strcpy(clients[i].name, buffer + 6);
            } else if (strncmp(buffer, "/quit", 5) == 0) {
                // Disconnect the client
                break;
            } else {
                // Broadcast the message to all other clients
                sprintf(buffer, "%s: %s\n", clients[i].name, buffer);
                for (j = 0; j < MAX_CLIENTS; j++) {
                    if (clients[j].socket != 0 && clients[j].socket != client_socket) {
                        send(clients[j].socket, buffer, strlen(buffer), 0);
                    }
                }
            }
        }

        // Remove the client from the list of connected clients
        for (i = 0; i < MAX_CLIENTS; i++) {
            if (clients[i].socket == client_socket) {
                clients[i].socket = 0;
                strcpy(clients[i].name, "");
                break;
            }
        }

        // Broadcast the client's departure to all other clients
        sprintf(buffer, "%s has left the chat.\n", clients[i].name);
        for (j = 0; j < MAX_CLIENTS; j++) {
            if (clients[j].socket != 0) {
                send(clients[j].socket, buffer, strlen(buffer), 0);
            }
        }
    }

    // Close the server socket
    close(server_socket);

    return 0;
}