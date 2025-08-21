//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>

#define PORT 8080
#define MAX_CLIENTS 10

struct client {
    int socket;
    char name[32];
};

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_len;
    char buffer[1024];
    int num_clients = 0;
    struct client clients[MAX_CLIENTS];

    // Create the server socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Error: socket() failed");
        exit(EXIT_FAILURE);
    }

    // Set the server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    // Bind the server socket to the address
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Error: bind() failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(server_socket, MAX_CLIENTS) < 0) {
        perror("Error: listen() failed");
        exit(EXIT_FAILURE);
    }

    // Main loop
    while (1) {
        // Accept a new connection
        client_addr_len = sizeof(client_addr);
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_addr_len);
        if (client_socket < 0) {
            perror("Error: accept() failed");
            continue;
        }

        // Add the new client to the list of clients
        clients[num_clients].socket = client_socket;
        strcpy(clients[num_clients].name, "Anonymous");
        num_clients++;

        // Send a welcome message to the new client
        memset(buffer, 0, sizeof(buffer));
        sprintf(buffer, "Welcome to the post-apocalyptic chat server!");
        if (send(client_socket, buffer, strlen(buffer), 0) < 0) {
            perror("Error: send() failed");
            continue;
        }

        // Broadcast the new client's arrival to the other clients
        memset(buffer, 0, sizeof(buffer));
        sprintf(buffer, "%s has joined the chat", clients[num_clients].name);
        for (int i = 0; i < num_clients; i++) {
            if (send(clients[i].socket, buffer, strlen(buffer), 0) < 0) {
                perror("Error: send() failed");
                continue;
            }
        }

        // Handle the new client's messages
        while (1) {
            // Receive a message from the client
            memset(buffer, 0, sizeof(buffer));
            if (recv(client_socket, buffer, sizeof(buffer), 0) <= 0) {
                // Client has disconnected
                break;
            }

            // Broadcast the message to the other clients
            memset(buffer, 0, sizeof(buffer));
            sprintf(buffer, "%s: %s", clients[num_clients].name, buffer);
            for (int i = 0; i < num_clients; i++) {
                if (send(clients[i].socket, buffer, strlen(buffer), 0) < 0) {
                    perror("Error: send() failed");
                    continue;
                }
            }
        }

        // Remove the disconnected client from the list of clients
        for (int i = 0; i < num_clients; i++) {
            if (clients[i].socket == client_socket) {
                clients[i] = clients[num_clients - 1];
                num_clients--;
                break;
            }
        }

        // Broadcast the disconnected client's departure to the other clients
        memset(buffer, 0, sizeof(buffer));
        sprintf(buffer, "%s has left the chat", clients[num_clients].name);
        for (int i = 0; i < num_clients; i++) {
            if (send(clients[i].socket, buffer, strlen(buffer), 0) < 0) {
                perror("Error: send() failed");
                continue;
            }
        }
    }

    // Close the server socket
    close(server_socket);

    return 0;
}