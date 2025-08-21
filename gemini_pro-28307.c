//GEMINI-pro DATASET v1.0 Category: Binary Converter ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <errno.h>

#define PORT 5555
#define MAX_CLIENTS 10

struct client {
    int fd;
    struct sockaddr_in addr;
    socklen_t addr_len;
    char* buffer;
    size_t buffer_len;
    size_t buffer_pos;
};

struct server {
    int fd;
    struct sockaddr_in addr;
    socklen_t addr_len;
    struct client* clients[MAX_CLIENTS];
    int num_clients;
};

void server_init(struct server* server) {
    server->fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server->fd < 0) {
        perror("socket");
        exit(1);
    }

    memset(&server->addr, 0, sizeof(server->addr));
    server->addr.sin_family = AF_INET;
    server->addr.sin_addr.s_addr = INADDR_ANY;
    server->addr.sin_port = htons(PORT);

    if (bind(server->fd, (struct sockaddr*)&server->addr, sizeof(server->addr)) < 0) {
        perror("bind");
        exit(1);
    }

    if (listen(server->fd, MAX_CLIENTS) < 0) {
        perror("listen");
        exit(1);
    }

    server->num_clients = 0;
}

void server_accept(struct server* server) {
    struct client* client = malloc(sizeof(struct client));
    if (client == NULL) {
        perror("malloc");
        exit(1);
    }

    client->fd = accept(server->fd, (struct sockaddr*)&client->addr, &client->addr_len);
    if (client->fd < 0) {
        perror("accept");
        exit(1);
    }

    client->buffer = malloc(4096);
    if (client->buffer == NULL) {
        perror("malloc");
        exit(1);
    }

    client->buffer_len = 4096;
    client->buffer_pos = 0;

    server->clients[server->num_clients++] = client;
}

void server_recv(struct server* server, struct client* client) {
    ssize_t bytes_read = recv(client->fd, client->buffer + client->buffer_pos, client->buffer_len - client->buffer_pos, 0);
    if (bytes_read < 0) {
        perror("recv");
        exit(1);
    } else if (bytes_read == 0) {
        // client closed connection
        server_close(server, client);
    } else {
        client->buffer_pos += bytes_read;
        server_process(server, client);
    }
}

void server_process(struct server* server, struct client* client) {
    // process client data here
    // ...

    // send response to client
    if (send(client->fd, "OK", 2, 0) < 0) {
        perror("send");
        exit(1);
    }
}

void server_close(struct server* server, struct client* client) {
    close(client->fd);
    free(client->buffer);
    free(client);

    // remove client from list of clients
    int i;
    for (i = 0; i < server->num_clients; i++) {
        if (server->clients[i] == client) {
            server->clients[i] = server->clients[server->num_clients - 1];
            server->num_clients--;
            break;
        }
    }
}

void server_loop(struct server* server) {
    while (1) {
        fd_set read_fds;
        FD_ZERO(&read_fds);
        FD_SET(server->fd, &read_fds);

        int max_fd = server->fd;
        int i;
        for (i = 0; i < server->num_clients; i++) {
            FD_SET(server->clients[i]->fd, &read_fds);
            if (server->clients[i]->fd > max_fd) {
                max_fd = server->clients[i]->fd;
            }
        }

        int num_ready = select(max_fd + 1, &read_fds, NULL, NULL, NULL);
        if (num_ready < 0) {
            perror("select");
            exit(1);
        }

        if (FD_ISSET(server->fd, &read_fds)) {
            server_accept(server);
        }

        for (i = 0; i < server->num_clients; i++) {
            if (FD_ISSET(server->clients[i]->fd, &read_fds)) {
                server_recv(server, server->clients[i]);
            }
        }
    }
}

int main() {
    struct server server;
    server_init(&server);
    server_loop(&server);

    return 0;
}