//Falcon-180B DATASET v1.0 Category: Subnet Calculator ; Style: multiplayer
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

#define TRUE 1
#define FALSE 0
#define PORT 8080
#define BACKLOG 10

typedef struct client {
    int sock;
    struct sockaddr_in address;
    char name[20];
} client_t;

client_t clients[10];
int num_clients = 0;

void broadcast(int sender_socket, char *message) {
    for (int i = 0; i < num_clients; i++) {
        if (clients[i].sock!= sender_socket) {
            send(clients[i].sock, message, strlen(message), 0);
        }
    }
}

void handle_client(int client_socket) {
    char buffer[1024];
    while (TRUE) {
        memset(buffer, 0, sizeof(buffer));
        int bytes_received = recv(client_socket, buffer, sizeof(buffer), 0);
        if (bytes_received <= 0) {
            close(client_socket);
            num_clients--;
            break;
        }
        broadcast(client_socket, buffer);
    }
}

int main() {
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        printf("Error creating socket\n");
        return 1;
    }

    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error binding socket\n");
        return 2;
    }

    if (listen(server_socket, BACKLOG) == -1) {
        printf("Error listening on socket\n");
        return 3;
    }

    printf("Server listening on port %d\n", PORT);

    while (TRUE) {
        socklen_t addr_size = sizeof(struct sockaddr_in);
        int new_client_socket = accept(server_socket, (struct sockaddr *)&clients[num_clients].address, &addr_size);
        if (new_client_socket == -1) {
            printf("Error accepting connection\n");
            continue;
        }
        clients[num_clients].sock = new_client_socket;
        inet_ntop(AF_INET, &clients[num_clients].address.sin_addr, clients[num_clients].name, sizeof(clients[num_clients].name));
        printf("Client connected: %s\n", clients[num_clients].name);
        num_clients++;

        pthread_t thread_id;
        pthread_create(&thread_id, NULL, (void *)handle_client, (void *)&clients[num_clients - 1]);
    }

    close(server_socket);
    return 0;
}