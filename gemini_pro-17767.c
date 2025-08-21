//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CLIENTS 10
#define MAX_MSG_SIZE 1024

struct client {
    int sockfd;
    struct sockaddr_in addr;
    char name[MAX_MSG_SIZE];
};

struct server {
    int sockfd;
    struct sockaddr_in addr;
    struct client clients[MAX_CLIENTS];
    int num_clients;
};

void send_message(struct server *server, char *message) {
    for (int i = 0; i < server->num_clients; i++) {
        if (send(server->clients[i].sockfd, message, strlen(message), 0) == -1) {
            perror("send");
            exit(1);
        }
    }
}

void new_client(struct server *server, int sockfd) {
    server->num_clients++;
    server->clients[server->num_clients - 1].sockfd = sockfd;
    server->clients[server->num_clients - 1].addr = server->addr;
    
    char welcome_message[MAX_MSG_SIZE];
    sprintf(welcome_message, "Welcome to the chat server, %s!", inet_ntoa(server->clients[server->num_clients - 1].addr.sin_addr));
    send_message(server, welcome_message);
}

void remove_client(struct server *server, int sockfd) {
    for (int i = 0; i < server->num_clients; i++) {
        if (server->clients[i].sockfd == sockfd) {
            server->num_clients--;
            for (int j = i; j < server->num_clients; j++) {
                server->clients[j] = server->clients[j + 1];
            }
            break;
        }
    }
    send_message(server, "A client has left the chat.");
}

void handle_message(struct server *server, char *message, int sockfd) {
    for (int i = 0; i < server->num_clients; i++) {
        if (server->clients[i].sockfd == sockfd) {
            sprintf(message, "%s: %s", server->clients[i].name, message);
            send_message(server, message);
        }
    }
}

int main() {
    struct server server;
    server.sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (server.sockfd == -1) {
        perror("socket");
        exit(1);
    }

    server.addr.sin_family = AF_INET;
    server.addr.sin_port = htons(8080);
    server.addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(server.sockfd, (struct sockaddr *) &server.addr, sizeof(server.addr)) == -1) {
        perror("bind");
        exit(1);
    }

    if (listen(server.sockfd, MAX_CLIENTS) == -1) {
        perror("listen");
        exit(1);
    }

    fd_set master_set;
    FD_ZERO(&master_set);
    FD_SET(server.sockfd, &master_set);

    while (1) {
        fd_set read_set = master_set;
        if (select(server.sockfd + 1, &read_set, NULL, NULL, NULL) == -1) {
            perror("select");
            exit(1);
        }

        if (FD_ISSET(server.sockfd, &read_set)) {
            int new_sockfd = accept(server.sockfd, (struct sockaddr *) &server.addr, (socklen_t *) &server.addr);
            if (new_sockfd == -1) {
                perror("accept");
                exit(1);
            }
            new_client(&server, new_sockfd);
        } else {
            for (int i = 0; i < server.num_clients; i++) {
                if (FD_ISSET(server.clients[i].sockfd, &read_set)) {
                    char message[MAX_MSG_SIZE];
                    if (recv(server.clients[i].sockfd, message, MAX_MSG_SIZE, 0) == -1) {
                        perror("recv");
                        exit(1);
                    }
                    if (strlen(message) == 0) {
                        remove_client(&server, server.clients[i].sockfd);
                        continue;
                    }
                    handle_message(&server, message, server.clients[i].sockfd);
                }
            }
        }
    }

    close(server.sockfd);
    return 0;
}