//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>

#define MAX_CLIENTS 100

struct client {
    int sockfd;
    struct sockaddr_in addr;
    char buf[1024];
    int buflen;
};

struct server {
    int sockfd;
    struct sockaddr_in addr;
    int num_clients;
    struct client clients[MAX_CLIENTS];
};

int create_server(struct server *server, int port) {
    server->sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (server->sockfd == -1) {
        perror("socket");
        return -1;
    }

    int flags = fcntl(server->sockfd, F_GETFL, 0);
    if (flags == -1) {
        perror("fcntl");
        return -1;
    }

    if (fcntl(server->sockfd, F_SETFL, flags | O_NONBLOCK) == -1) {
        perror("fcntl");
        return -1;
    }

    server->addr.sin_family = AF_INET;
    server->addr.sin_addr.s_addr = INADDR_ANY;
    server->addr.sin_port = htons(port);

    if (bind(server->sockfd, (struct sockaddr *) &server->addr, sizeof(server->addr)) == -1) {
        perror("bind");
        return -1;
    }

    if (listen(server->sockfd, MAX_CLIENTS) == -1) {
        perror("listen");
        return -1;
    }

    return 0;
}

void close_server(struct server *server) {
    close(server->sockfd);
}

int add_client(struct server *server, int sockfd) {
    if (server->num_clients == MAX_CLIENTS) {
        return -1;
    }

    struct client client;
    client.sockfd = sockfd;
    client.buflen = 0;

    server->clients[server->num_clients++] = client;

    return 0;
}

void remove_client(struct server *server, int idx) {
    if (idx >= server->num_clients) {
        return;
    }

    close(server->clients[idx].sockfd);

    for (int i = idx; i < server->num_clients - 1; i++) {
        server->clients[i] = server->clients[i + 1];
    }

    server->num_clients--;
}

int handle_client(struct server *server, int idx) {
    struct client *client = &server->clients[idx];

    ssize_t bytes_read = recv(client->sockfd, client->buf + client->buflen, sizeof(client->buf) - client->buflen, 0);
    if (bytes_read == -1) {
        if (errno == EAGAIN) {
            return 0;
        } else {
            perror("recv");
            return -1;
        }
    }

    client->buflen += bytes_read;

    char *newline = memchr(client->buf, '\n', client->buflen);
    if (newline != NULL) {
        *newline = '\0';

        printf("Received message from client %d: %s\n", idx, client->buf);

        int bytes_sent = send(client->sockfd, client->buf, client->buflen, 0);
        if (bytes_sent == -1) {
            perror("send");
            return -1;
        }

        client->buflen = 0;
    }

    return 0;
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <port>\n", argv[0]);
        return EXIT_FAILURE;
    }

    int port = atoi(argv[1]);

    struct server server;
    if (create_server(&server, port) == -1) {
        return EXIT_FAILURE;
    }

    while (1) {
        // Accept new clients
        int new_sockfd = accept(server.sockfd, (struct sockaddr *) &server.addr, (socklen_t *) &server.addr);
        if (new_sockfd == -1) {
            if (errno == EAGAIN) {
                continue;
            } else {
                perror("accept");
                break;
            }
        }

        if (add_client(&server, new_sockfd) == -1) {
            close(new_sockfd);
            continue;
        }

        // Handle existing clients
        for (int i = 0; i < server.num_clients; i++) {
            if (handle_client(&server, i) == -1) {
                remove_client(&server, i);
            }
        }
    }

    close_server(&server);

    return EXIT_SUCCESS;
}