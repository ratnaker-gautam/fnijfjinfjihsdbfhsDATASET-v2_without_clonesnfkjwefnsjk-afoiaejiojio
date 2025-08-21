//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: ephemeral
#include <arpa/inet.h>
#include <errno.h>
#include <fcntl.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/select.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>

#define PORT 8080

struct client {
    int fd;
    char *name;
};

struct server {
    int fd;
    struct client *clients;
    int num_clients;
};

struct message {
    char *sender;
    char *text;
};

struct server *server_new() {
    struct server *server = malloc(sizeof(*server));
    if (!server) {
        perror("malloc");
        return NULL;
    }

    server->fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server->fd == -1) {
        perror("socket");
        free(server);
        return NULL;
    }

    struct sockaddr_in addr = {
        .sin_family = AF_INET,
        .sin_port = htons(PORT),
        .sin_addr = { .s_addr = INADDR_ANY },
    };

    if (bind(server->fd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
        perror("bind");
        close(server->fd);
        free(server);
        return NULL;
    }

    if (listen(server->fd, 5) == -1) {
        perror("listen");
        close(server->fd);
        free(server);
        return NULL;
    }

    server->clients = malloc(sizeof(*server->clients));
    if (!server->clients) {
        perror("malloc");
        close(server->fd);
        free(server);
        return NULL;
    }

    server->num_clients = 0;

    return server;
}

void server_free(struct server *server) {
    close(server->fd);
    free(server->clients);
    free(server);
}

int server_add_client(struct server *server, int fd) {
    if (server->num_clients >= 10) {
        return -1;
    }

    server->clients[server->num_clients].fd = fd;
    server->clients[server->num_clients].name = NULL;
    server->num_clients++;

    return 0;
}

int server_remove_client(struct server *server, int fd) {
    int i;

    for (i = 0; i < server->num_clients; i++) {
        if (server->clients[i].fd == fd) {
            break;
        }
    }

    if (i == server->num_clients) {
        return -1;
    }

    close(server->clients[i].fd);
    free(server->clients[i].name);
    server->num_clients--;

    for (; i < server->num_clients; i++) {
        server->clients[i] = server->clients[i + 1];
    }

    return 0;
}

int server_handle_client(struct server *server, int fd) {
    char buffer[1024];
    int n;

    n = read(fd, buffer, sizeof(buffer));
    if (n == -1) {
        perror("read");
        return -1;
    } else if (n == 0) {
        server_remove_client(server, fd);
        return 0;
    }

    buffer[n] = '\0';

    char *name = strtok(buffer, ":");
    char *text = strtok(NULL, "\n");

    if (!name || !text) {
        return -1;
    }

    struct message message = {
        .sender = name,
        .text = text,
    };

    int i;

    for (i = 0; i < server->num_clients; i++) {
        if (server->clients[i].fd != fd) {
            write(server->clients[i].fd, &message, sizeof(message));
        }
    }

    return 0;
}

int main() {
    struct server *server = server_new();
    if (!server) {
        return EXIT_FAILURE;
    }

    fd_set rfds;
    FD_ZERO(&rfds);

    while (1) {
        FD_SET(server->fd, &rfds);

        int max_fd = server->fd;

        int i;

        for (i = 0; i < server->num_clients; i++) {
            FD_SET(server->clients[i].fd, &rfds);
            if (server->clients[i].fd > max_fd) {
                max_fd = server->clients[i].fd;
            }
        }

        if (select(max_fd + 1, &rfds, NULL, NULL, NULL) == -1) {
            perror("select");
            break;
        }

        if (FD_ISSET(server->fd, &rfds)) {
            int client_fd = accept(server->fd, NULL, NULL);
            if (client_fd == -1) {
                perror("accept");
                continue;
            }

            if (server_add_client(server, client_fd) == -1) {
                close(client_fd);
                continue;
            }
        }

        for (i = 0; i < server->num_clients; i++) {
            if (FD_ISSET(server->clients[i].fd, &rfds)) {
                if (server_handle_client(server, server->clients[i].fd) == -1) {
                    server_remove_client(server, server->clients[i].fd);
                }
            }
        }
    }

    server_free(server);

    return EXIT_SUCCESS;
}