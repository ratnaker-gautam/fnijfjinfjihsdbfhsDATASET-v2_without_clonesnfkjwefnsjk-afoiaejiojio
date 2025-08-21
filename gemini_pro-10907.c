//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/types.h>

#define MAX_CLIENTS 10
#define MAX_MSG_SIZE 1024

// Client data structure
typedef struct client {
    int sockfd;
    char name[MAX_MSG_SIZE];
} client_t;

// Server data structure
typedef struct server {
    int sockfd;
    int num_clients;
    client_t clients[MAX_CLIENTS];
} server_t;

// Create a new server
server_t *server_new() {
    server_t *server = malloc(sizeof(server_t));
    server->sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (server->sockfd < 0) {
        perror("socket");
        return NULL;
    }

    // Set the server address and port
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);

    // Bind the socket to the server address
    if (bind(server->sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind");
        return NULL;
    }

    // Listen for incoming connections
    if (listen(server->sockfd, MAX_CLIENTS) < 0) {
        perror("listen");
        return NULL;
    }

    return server;
}

// Free the server
void server_free(server_t *server) {
    close(server->sockfd);
    free(server);
}

// Add a new client to the server
int server_add_client(server_t *server, int sockfd) {
    if (server->num_clients >= MAX_CLIENTS) {
        return -1;
    }

    // Get the client's name
    char name[MAX_MSG_SIZE];
    if (recv(sockfd, name, MAX_MSG_SIZE, 0) <= 0) {
        perror("recv");
        return -1;
    }

    // Add the client to the server
    client_t client = {sockfd, name};
    server->clients[server->num_clients++] = client;

    return 0;
}

// Remove a client from the server
void server_remove_client(server_t *server, int sockfd) {
    for (int i = 0; i < server->num_clients; i++) {
        if (server->clients[i].sockfd == sockfd) {
            // Move the last client to the current position
            server->clients[i] = server->clients[server->num_clients - 1];
            server->num_clients--;
            return;
        }
    }
}

// Send a message to all clients
void server_broadcast(server_t *server, char *msg) {
    for (int i = 0; i < server->num_clients; i++) {
        if (send(server->clients[i].sockfd, msg, strlen(msg), 0) < 0) {
            perror("send");
        }
    }
}

// Main function
int main() {
    // Create a new server
    server_t *server = server_new();
    if (server == NULL) {
        return -1;
    }

    // Main loop
    while (1) {
        // Accept a new connection
        int new_sockfd = accept(server->sockfd, NULL, NULL);
        if (new_sockfd < 0) {
            perror("accept");
            continue;
        }

        // Add the new client to the server
        if (server_add_client(server, new_sockfd) < 0) {
            close(new_sockfd);
            continue;
        }

        // Broadcast the new client's name to all other clients
        char msg[MAX_MSG_SIZE];
        snprintf(msg, MAX_MSG_SIZE, "%s has joined the chat.", server->clients[server->num_clients - 1].name);
        server_broadcast(server, msg);

        // Main loop for the new client
        while (1) {
            // Receive a message from the client
            char msg[MAX_MSG_SIZE];
            if (recv(new_sockfd, msg, MAX_MSG_SIZE, 0) <= 0) {
                perror("recv");
                break;
            }

            // Broadcast the message to all other clients
            snprintf(msg, MAX_MSG_SIZE, "%s: %s", server->clients[server->num_clients - 1].name, msg);
            server_broadcast(server, msg);
        }

        // Remove the client from the server
        server_remove_client(server, new_sockfd);

        // Broadcast the client's departure to all other clients
        snprintf(msg, MAX_MSG_SIZE, "%s has left the chat.", server->clients[server->num_clients - 1].name);
        server_broadcast(server, msg);
    }

    // Free the server
    server_free(server);

    return 0;
}