//Falcon-180B DATASET v1.0 Category: Chat server ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>
#include <pthread.h>

#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

struct client {
    int sock;
    char name[20];
    char buffer[BUFFER_SIZE];
};

struct client clients[MAX_CLIENTS];
int num_clients = 0;

void *handle_client(void *arg) {
    int client_sock = *(int *) arg;
    struct client *client = &clients[client_sock];

    while (1) {
        memset(client->buffer, 0, BUFFER_SIZE);
        int bytes_received = recv(client_sock, client->buffer, BUFFER_SIZE, 0);

        if (bytes_received <= 0) {
            break;
        }

        char *message = strtok(client->buffer, " ");
        while (message!= NULL) {
            send(client_sock, message, strlen(message), 0);
            send(client_sock, " ", 1, 0);
            message = strtok(NULL, " ");
        }
    }

    close(client_sock);
    num_clients--;
}

void broadcast_message(int sender_sock, char *message) {
    for (int i = 0; i < num_clients; i++) {
        if (i!= sender_sock) {
            send(clients[i].sock, message, strlen(message), 0);
        }
    }
}

int main() {
    int server_sock = socket(AF_INET, SOCK_STREAM, 0);

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    bind(server_sock, (struct sockaddr *) &server_addr, sizeof(server_addr));
    listen(server_sock, 10);

    printf("Server started on port 8080\n");

    while (1) {
        int client_sock = accept(server_sock, NULL, NULL);

        if (num_clients >= MAX_CLIENTS) {
            send(client_sock, "Server is full", strlen("Server is full"), 0);
            close(client_sock);
        } else {
            strcpy(clients[num_clients].name, "Client");
            clients[num_clients].sock = client_sock;
            num_clients++;

            pthread_t thread_id;
            pthread_create(&thread_id, NULL, handle_client, (void *) &clients[num_clients - 1].sock);
        }
    }

    return 0;
}