//GEMINI-pro DATASET v1.0 Category: Data recovery tool ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 5555
#define MAX_CLIENTS 10
#define MAX_DATA_SIZE 1024

struct client {
    int socket;
    char name[32];
    int score;
};

struct server {
    int socket;
    struct client clients[MAX_CLIENTS];
    int num_clients;
};

void init_server(struct server *server) {
    server->socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server->socket == -1) {
        perror("socket");
        exit(1);
    }

    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(PORT);
    addr.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(server->socket, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
        perror("bind");
        exit(1);
    }

    if (listen(server->socket, MAX_CLIENTS) == -1) {
        perror("listen");
        exit(1);
    }

    server->num_clients = 0;
}

void accept_clients(struct server *server) {
    while (server->num_clients < MAX_CLIENTS) {
        int client_socket = accept(server->socket, NULL, NULL);
        if (client_socket == -1) {
            perror("accept");
            continue;
        }

        struct client client;
        client.socket = client_socket;
        strcpy(client.name, "Unknown");
        client.score = 0;

        server->clients[server->num_clients] = client;
        server->num_clients++;

        printf("Client connected: %s\n", client.name);
    }
}

void handle_clients(struct server *server) {
    while (1) {
        fd_set read_fds;
        FD_ZERO(&read_fds);

        for (int i = 0; i < server->num_clients; i++) {
            FD_SET(server->clients[i].socket, &read_fds);
        }

        struct timeval timeout;
        timeout.tv_sec = 1;
        timeout.tv_usec = 0;

        int activity = select(FD_SETSIZE, &read_fds, NULL, NULL, &timeout);
        if (activity == -1) {
            perror("select");
            continue;
        }

        for (int i = 0; i < server->num_clients; i++) {
            if (FD_ISSET(server->clients[i].socket, &read_fds)) {
                char data[MAX_DATA_SIZE];
                int data_size = recv(server->clients[i].socket, data, MAX_DATA_SIZE, 0);

                if (data_size == -1) {
                    perror("recv");
                    continue;
                }

                data[data_size] = '\0';

                printf("Received data from client %s: %s\n", server->clients[i].name, data);

                if (strcmp(data, "quit") == 0) {
                    close(server->clients[i].socket);
                    server->clients[i] = server->clients[server->num_clients - 1];
                    server->num_clients--;

                    printf("Client disconnected: %s\n", server->clients[i].name);
                } else {
                    // Handle data from client
                }
            }
        }
    }
}

int main() {
    struct server server;
    init_server(&server);
    accept_clients(&server);
    handle_clients(&server);

    return 0;
}