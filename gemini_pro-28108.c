//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>

#define SERVER_PORT 8080
#define MAX_CONNECTIONS 5

typedef struct {
    int socket;
    char name[256];
} Client;

Client clients[MAX_CONNECTIONS];
int num_clients = 0;

void handle_client(int client_socket) {
    char buffer[256];
    int bytes_received;

    while ((bytes_received = recv(client_socket, buffer, sizeof(buffer), 0)) > 0) {
        // Process the received message
        if (strncmp(buffer, "/name", 5) == 0) {
            // Client is setting their name
            strcpy(clients[client_socket].name, buffer + 6);
            printf("Client %d set name to %s\n", client_socket, clients[client_socket].name);
        } else if (strncmp(buffer, "/msg", 4) == 0) {
            // Client is sending a message
            char recipient[256];
            char message[256];
            sscanf(buffer + 5, "%s %s", recipient, message);
            int recipient_socket = -1;
            for (int i = 0; i < num_clients; i++) {
                if (strcmp(clients[i].name, recipient) == 0) {
                    recipient_socket = clients[i].socket;
                    break;
                }
            }
            if (recipient_socket != -1) {
                // Recipient found, send message
                send(recipient_socket, message, strlen(message), 0);
                printf("Client %d sent message to %s: %s\n", client_socket, recipient, message);
            } else {
                // Recipient not found, send error message
                send(client_socket, "Recipient not found", 19, 0);
                printf("Client %d sent message to non-existent recipient %s\n", client_socket, recipient);
            }
        } else if (strncmp(buffer, "/quit", 5) == 0) {
            // Client is quitting
            printf("Client %d quit\n", client_socket);
            close(client_socket);
            num_clients--;
            for (int i = client_socket; i < num_clients; i++) {
                clients[i] = clients[i + 1];
            }
            break;
        } else {
            // Unknown command, send error message
            send(client_socket, "Unknown command", 15, 0);
            printf("Client %d sent unknown command: %s\n", client_socket, buffer);
        }
    }
}

int main() {
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("socket");
        return EXIT_FAILURE;
    }

    struct sockaddr_in server_address;
    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(SERVER_PORT);

    if (bind(server_socket, (struct sockaddr *) &server_address, sizeof(server_address)) == -1) {
        perror("bind");
        return EXIT_FAILURE;
    }

    if (listen(server_socket, MAX_CONNECTIONS) == -1) {
        perror("listen");
        return EXIT_FAILURE;
    }

    printf("Chat server listening on port %d\n", SERVER_PORT);

    while (1) {
        int client_socket = accept(server_socket, NULL, NULL);
        if (client_socket == -1) {
            perror("accept");
            continue;
        }

        if (num_clients == MAX_CONNECTIONS) {
            // Server is full, send error message to client
            send(client_socket, "Server full", 11, 0);
            close(client_socket);
            continue;
        }

        // Add client to list of connected clients
        clients[num_clients].socket = client_socket;
        strcpy(clients[num_clients].name, "Anonymous");
        num_clients++;

        // Create a thread to handle the client
        pthread_t thread;
        pthread_create(&thread, NULL, (void *) handle_client, (void *) client_socket);
    }

    close(server_socket);
    return EXIT_SUCCESS;
}