//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define MAX_CLIENT_CONNECTIONS 10
#define PORT_RANGE 1024

struct castle {
    int sock;
    char name[50];
    int port;
};

void setup_castles(void) {
    int i;

    for (i = 0; i < MAX_CLIENT_CONNECTIONS; i++) {
        struct castle *castle = (struct castle *)malloc(sizeof(struct castle));
        castle->sock = socket(AF_INET, SOCK_STREAM, 0);
        castle->name[0] = '\0';
        castle->port = get_random_port();

        printf("Lord %s of castle %s is online on port %d\n",
               castle->name, castle->name, castle->port);
    }
}

int get_random_port(void) {
    int range = PORT_RANGE;
    int port = rand() % range + 1;

    return port;
}

void serve_castle(int sock) {
    struct castle *castle;

    while (1) {
        castle = (struct castle *)accept(sock, NULL, NULL);
        printf("Sir %s of castle %s has connected on port %d\n",
               castle->name, castle->name, castle->port);

        // serve the castle
        serve_castle_requests(castle);
    }
}

void serve_castle_requests(struct castle *castle) {
    char request[1024];
    char response[1024];

    while (1) {
        read(castle->sock, request, 1024);
        printf("Received request from %s of castle %s: %s\n",
               castle->name, castle->name, request);

        // handle the request
        if (strcmp(request, "HELLO") == 0) {
            response[0] = 'H';
            response[1] = 'E';
            response[2] = 'L';
            response[3] = 'L';
            response[4] = 'O';
            send(castle->sock, response, 5, 0);
        } else if (strcmp(request, "ATTACK") == 0) {
            // handle attack request
            send(castle->sock, "You have been attacked!", 13, 0);
        } else {
            response[0] = 'E';
            response[1] = 'R';
            response[2] = 'R';
            response[3] = 'O';
            response[4] = 'R';
            send(castle->sock, response, 5, 0);
        }
    }
}

int main(void) {
    setup_castles();

    for (int i = 0; i < MAX_CLIENT_CONNECTIONS; i++) {
        serve_castle(i + 1);
    }

    return 0;
}