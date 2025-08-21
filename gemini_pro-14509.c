//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define MAX_CONNECTIONS 10
#define MAX_BUFFER_SIZE 1024

struct client {
    int sockfd;
    char *name;
};

struct server {
    int sockfd;
    struct client clients[MAX_CONNECTIONS];
    int num_clients;
};

void init_server(struct server *server) {
    server->sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (server->sockfd == -1) {
        perror("socket");
        exit(1);
    }

    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(server->sockfd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
        perror("bind");
        exit(1);
    }

    if (listen(server->sockfd, MAX_CONNECTIONS) == -1) {
        perror("listen");
        exit(1);
    }
}

void add_client(struct server *server, int sockfd) {
    if (server->num_clients == MAX_CONNECTIONS) {
        printf("Server is full\n");
        close(sockfd);
        return;
    }

    char buf[MAX_BUFFER_SIZE];
    memset(buf, 0, sizeof(buf));
    if (recv(sockfd, buf, MAX_BUFFER_SIZE, 0) == -1) {
        perror("recv");
        close(sockfd);
        return;
    }

    char *name = strdup(buf);

    struct client client;
    client.sockfd = sockfd;
    client.name = name;

    server->clients[server->num_clients] = client;
    server->num_clients++;

    printf("Client %s connected\n", name);
}

void remove_client(struct server *server, int sockfd) {
    for (int i = 0; i < server->num_clients; i++) {
        if (server->clients[i].sockfd == sockfd) {
            free(server->clients[i].name);
            server->clients[i] = server->clients[server->num_clients - 1];
            server->num_clients--;
            printf("Client %s disconnected\n", server->clients[i].name);
            break;
        }
    }
}

void handle_client(struct server *server, int sockfd) {
    char buf[MAX_BUFFER_SIZE];
    memset(buf, 0, sizeof(buf));
    if (recv(sockfd, buf, MAX_BUFFER_SIZE, 0) <= 0) {
        remove_client(server, sockfd);
        close(sockfd);
        return;
    }

    printf("Client %s: %s\n", server->clients[sockfd].name, buf);

    for (int i = 0; i < server->num_clients; i++) {
        if (server->clients[i].sockfd != sockfd) {
            if (send(server->clients[i].sockfd, buf, strlen(buf), 0) < 0) {
                perror("send");
                close(sockfd);
                return;
            }
        }
    }
}

void run_server(struct server *server) {
    fd_set read_fds;
    int max_fd = server->sockfd;

    while (1) {
        FD_ZERO(&read_fds);
        FD_SET(server->sockfd, &read_fds);

        for (int i = 0; i < server->num_clients; i++) {
            FD_SET(server->clients[i].sockfd, &read_fds);
            if (server->clients[i].sockfd > max_fd) {
                max_fd = server->clients[i].sockfd;
            }
        }

        if (select(max_fd + 1, &read_fds, NULL, NULL, NULL) == -1) {
            perror("select");
            exit(1);
        }

        if (FD_ISSET(server->sockfd, &read_fds)) {
            int new_sockfd = accept(server->sockfd, NULL, NULL);
            if (new_sockfd == -1) {
                perror("accept");
            } else {
                add_client(server, new_sockfd);
            }
        }

        for (int i = 0; i < server->num_clients; i++) {
            if (FD_ISSET(server->clients[i].sockfd, &read_fds)) {
                handle_client(server, server->clients[i].sockfd);
            }
        }
    }
}

int main() {
    struct server server;
    init_server(&server);
    run_server(&server);
    return 0;
}