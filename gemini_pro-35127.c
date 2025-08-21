//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>

// Server port
#define PORT 8080

// Maximum number of clients
#define MAX_CLIENTS 100

// Client structure
typedef struct client {
    int sockfd;
    char name[256];
} client_t;

// Server structure
typedef struct server {
    int sockfd;
    struct sockaddr_in addr;
    client_t clients[MAX_CLIENTS];
    int num_clients;
} server_t;

// Create a new server
server_t *server_new() {
    server_t *server = malloc(sizeof(server_t));
    if (server == NULL) {
        perror("malloc");
        return NULL;
    }

    server->sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (server->sockfd == -1) {
        perror("socket");
        free(server);
        return NULL;
    }

    server->addr.sin_family = AF_INET;
    server->addr.sin_addr.s_addr = INADDR_ANY;
    server->addr.sin_port = htons(PORT);

    if (bind(server->sockfd, (struct sockaddr *)&server->addr, sizeof(server->addr)) == -1) {
        perror("bind");
        close(server->sockfd);
        free(server);
        return NULL;
    }

    if (listen(server->sockfd, MAX_CLIENTS) == -1) {
        perror("listen");
        close(server->sockfd);
        free(server);
        return NULL;
    }

    server->num_clients = 0;

    return server;
}

// Free a server
void server_free(server_t *server) {
    close(server->sockfd);
    free(server);
}

// Add a client to the server
int server_add_client(server_t *server, client_t *client) {
    if (server->num_clients >= MAX_CLIENTS) {
        return -1;
    }

    server->clients[server->num_clients++] = *client;

    return 0;
}

// Remove a client from the server
void server_remove_client(server_t *server, client_t *client) {
    int i;

    for (i = 0; i < server->num_clients; i++) {
        if (&server->clients[i] == client) {
            break;
        }
    }

    if (i < server->num_clients) {
        server->clients[i] = server->clients[server->num_clients - 1];
        server->num_clients--;
    }
}

// Send a message to all clients
void server_broadcast(server_t *server, char *message) {
    int i;

    for (i = 0; i < server->num_clients; i++) {
        send(server->clients[i].sockfd, message, strlen(message), 0);
    }
}

// Handle a client connection
void server_handle_client(server_t *server, client_t *client) {
    char buffer[1024];
    int n;

    while ((n = recv(client->sockfd, buffer, sizeof(buffer), 0)) > 0) {
        buffer[n] = '\0';

        if (strcmp(buffer, "/quit") == 0) {
            server_remove_client(server, client);
            break;
        } else {
            server_broadcast(server, buffer);
        }
    }

    close(client->sockfd);
}

// Start the server
int server_start(server_t *server) {
    fd_set readfds;
    struct timeval timeout;

    while (1) {
        FD_ZERO(&readfds);
        FD_SET(server->sockfd, &readfds);

        timeout.tv_sec = 1;
        timeout.tv_usec = 0;

        if (select(server->sockfd + 1, &readfds, NULL, NULL, &timeout) == -1) {
            perror("select");
            return -1;
        }

        if (FD_ISSET(server->sockfd, &readfds)) {
            struct sockaddr_in client_addr;
            socklen_t client_addr_len = sizeof(client_addr);
            int client_sockfd;

            client_sockfd = accept(server->sockfd, (struct sockaddr *)&client_addr, &client_addr_len);
            if (client_sockfd == -1) {
                perror("accept");
                continue;
            }

            client_t client;
            client.sockfd = client_sockfd;

            if (server_add_client(server, &client) == -1) {
                close(client_sockfd);
                continue;
            }

            server_broadcast(server, "A new client has joined the chat!");
        }

        int i;
        for (i = 0; i < server->num_clients; i++) {
            if (FD_ISSET(server->clients[i].sockfd, &readfds)) {
                server_handle_client(server, &server->clients[i]);
            }
        }
    }

    return 0;
}

int main() {
    server_t *server = server_new();
    if (server == NULL) {
        return 1;
    }

    if (server_start(server) == -1) {
        server_free(server);
        return 1;
    }

    server_free(server);

    return 0;
}