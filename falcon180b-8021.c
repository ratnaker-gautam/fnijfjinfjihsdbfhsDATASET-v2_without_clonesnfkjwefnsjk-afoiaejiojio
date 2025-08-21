//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define PORT 1234
#define MAX_CLIENTS 10
#define MAX_COMMAND_LEN 100

int clients[MAX_CLIENTS];
int num_clients = 0;

void broadcast(int sender_socket, char message[MAX_COMMAND_LEN]) {
    for (int i = 0; i < num_clients; i++) {
        if (i!= sender_socket) {
            send(clients[i], message, strlen(message), 0);
        }
    }
}

int main() {
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    bind(server_socket, (struct sockaddr*)&server_addr, sizeof(server_addr));
    listen(server_socket, MAX_CLIENTS);

    printf("Server listening on port %d\n", PORT);

    while (1) {
        int client_socket = accept(server_socket, NULL, NULL);
        if (num_clients >= MAX_CLIENTS) {
            send(client_socket, "Server full\n", strlen("Server full\n"), 0);
            close(client_socket);
        }
        else {
            clients[num_clients] = client_socket;
            num_clients++;
            printf("Client %d connected\n", num_clients-1);
            char welcome_message[MAX_COMMAND_LEN];
            sprintf(welcome_message, "Client %d joined\n", num_clients-1);
            broadcast(client_socket, welcome_message);
        }
    }

    return 0;
}