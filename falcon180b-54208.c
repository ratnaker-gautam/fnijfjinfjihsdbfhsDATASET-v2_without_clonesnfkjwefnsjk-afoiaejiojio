//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <signal.h>

#define TRUE 1
#define FALSE 0
#define DEBUG 0

#define SERVER_PORT 8080
#define MAX_CLIENTS 10
#define BACKLOG 10

int listen_socket;
int client_sockets[MAX_CLIENTS];
int num_clients = 0;

void signal_handler(int signum) {
    for (int i = 0; i < num_clients; i++) {
        close(client_sockets[i]);
    }
    exit(0);
}

void accept_connections() {
    while (TRUE) {
        int new_socket = accept(listen_socket, NULL, NULL);
        if (new_socket == -1) {
            printf("Error accepting new connection\n");
            continue;
        }
        if (num_clients >= MAX_CLIENTS) {
            close(new_socket);
            printf("Too many clients\n");
            continue;
        }
        client_sockets[num_clients++] = new_socket;
    }
}

void send_response(int client_socket, char* response) {
    send(client_socket, response, strlen(response), 0);
}

int main() {
    signal(SIGINT, signal_handler);

    listen_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_socket == -1) {
        printf("Error creating socket\n");
        return 1;
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(SERVER_PORT);

    if (bind(listen_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error binding socket\n");
        return 1;
    }

    if (listen(listen_socket, BACKLOG) == -1) {
        printf("Error listening on socket\n");
        return 1;
    }

    printf("Server started on port %d\n", SERVER_PORT);

    accept_connections();

    return 0;
}