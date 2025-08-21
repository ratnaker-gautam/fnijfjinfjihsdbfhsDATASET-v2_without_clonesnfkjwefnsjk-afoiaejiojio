//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CLIENT_CONNECTIONS 5
#define PORT_RANGE 1024

struct castle {
    int sock;
    char name[50];
    int port;
};

void castle_create(struct castle *castle, char *name, int port) {
    castle->sock = socket(AF_INET, SOCK_STREAM, 0);
    if (castle->sock == -1) {
        perror("Error creating socket");
        return;
    }
    strcpy(castle->name, name);
    castle->port = port;
}

void castle_destroy(struct castle *castle) {
    if (castle->sock != -1) {
        close(castle->sock);
    }
}

void castle_listen(struct castle *castle) {
    if (listen(castle->sock, MAX_CLIENT_CONNECTIONS) == -1) {
        perror("Error listening on port");
        return;
    }
    printf("Castle %s listening on port %d...\n", castle->name, castle->port);
}

void castle_accept(struct castle *castle) {
    socklen_t client_len = sizeof(struct castle);
    struct castle client;
    if (accept(castle->sock, (struct sockaddr *)&client, &client_len) == -1) {
        perror("Error accepting connection");
        return;
    }
    printf("New client connected from %s on port %d...\n", client.name, client.port);
}

int main() {
    struct castle castles[5];
    int i;

    for (i = 0; i < 5; i++) {
        castles[i].sock = -1;
        strcpy(castles[i].name, "Castle");
        castles[i].port = i * 100 + 1024;
        castle_create(&castles[i], castles[i].name, castles[i].port);
    }

    for (i = 0; i < 5; i++) {
        castle_listen(castles + i);
    }

    while (1) {
        for (i = 0; i < 5; i++) {
            if (castles[i].sock != -1) {
                castle_accept(castles + i);
            }
        }
    }

    return 0;
}