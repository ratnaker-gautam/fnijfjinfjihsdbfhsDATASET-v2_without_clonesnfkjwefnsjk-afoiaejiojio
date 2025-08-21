//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define SERVER_PORT 8080
#define MAX_CLIENTS 10

// Structure to store client information
typedef struct Client {
    int socket;
    char name[100];
} Client;

// Create a new client
Client* create_client(int socket, char* name) {
    Client* client = (Client*)malloc(sizeof(Client));
    client->socket = socket;
    strcpy(client->name, name);
    return client;
}

// Send a message to a client
int send_message(Client* client, char* message) {
    int length = strlen(message);
    int sent_bytes = send(client->socket, message, length, 0);
    return sent_bytes;
}

// Receive a message from a client
int receive_message(Client* client, char* buffer) {
    int received_bytes = recv(client->socket, buffer, 1024, 0);
    buffer[received_bytes] = '\0';
    return received_bytes;
}

// Main server loop
int main() {
    // Create a server socket
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("socket");
        exit(1);
    }

    // Set the server address
    struct sockaddr_in server_address;
    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(SERVER_PORT);
    server_address.sin_addr.s_addr = INADDR_ANY;

    // Bind the socket to the server address
    int bind_status = bind(server_socket, (struct sockaddr*)&server_address, sizeof(server_address));
    if (bind_status == -1) {
        perror("bind");
        exit(1);
    }

    // Listen for incoming connections
    int listen_status = listen(server_socket, MAX_CLIENTS);
    if (listen_status == -1) {
        perror("listen");
        exit(1);
    }

    // Initialize clients
    Client* clients[MAX_CLIENTS];
    for (int i = 0; i < MAX_CLIENTS; i++) {
        clients[i] = NULL;
    }

    // Main server loop
    while (1) {
        // Accept incoming connections
        fd_set read_fds;
        FD_ZERO(&read_fds);
        FD_SET(server_socket, &read_fds);
        for (int i = 0; i < MAX_CLIENTS; i++) {
            if (clients[i] != NULL) {
                FD_SET(clients[i]->socket, &read_fds);
            }
        }

        int select_status = select(server_socket + 1, &read_fds, NULL, NULL, NULL);
        if (select_status == -1) {
            perror("select");
            exit(1);
        }

        // Check for new connections
        if (FD_ISSET(server_socket, &read_fds)) {
            struct sockaddr_in client_address;
            socklen_t client_address_len = sizeof(client_address);
            int client_socket = accept(server_socket, (struct sockaddr*)&client_address, &client_address_len);
            if (client_socket == -1) {
                perror("accept");
                continue;
            }

            // Create a new client
            char name[100];
            int received_bytes = recv(client_socket, name, 100, 0);
            name[received_bytes] = '\0';
            Client* client = create_client(client_socket, name);

            // Add the client to the list of clients
            for (int i = 0; i < MAX_CLIENTS; i++) {
                if (clients[i] == NULL) {
                    clients[i] = client;
                    break;
                }
            }

            // Send a welcome message to the client
            char welcome_message[100];
            sprintf(welcome_message, "Welcome to the chat server, %s!", client->name);
            send_message(client, welcome_message);
        }

        // Check for messages from clients
        for (int i = 0; i < MAX_CLIENTS; i++) {
            if (clients[i] != NULL && FD_ISSET(clients[i]->socket, &read_fds)) {
                char message[1024];
                int received_bytes = receive_message(clients[i], message);
                if (received_bytes <= 0) {
                    // Client disconnected
                    close(clients[i]->socket);
                    free(clients[i]);
                    clients[i] = NULL;
                    continue;
                }

                // Broadcast the message to all clients
                for (int j = 0; j < MAX_CLIENTS; j++) {
                    if (clients[j] != NULL && clients[j] != clients[i]) {
                        char broadcast_message[1024];
                        sprintf(broadcast_message, "%s: %s", clients[i]->name, message);
                        send_message(clients[j], broadcast_message);
                    }
                }
            }
        }
    }

    // Close the server socket
    close(server_socket);

    // Free memory
    for (int i = 0; i < MAX_CLIENTS; i++) {
        if (clients[i] != NULL) {
            close(clients[i]->socket);
            free(clients[i]);
        }
    }

    return 0;
}