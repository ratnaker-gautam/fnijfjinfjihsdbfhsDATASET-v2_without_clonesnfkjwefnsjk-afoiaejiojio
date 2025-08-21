//Falcon-180B DATASET v1.0 Category: Chat server ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <pthread.h>

#define MAX_CLIENTS 10
#define MAX_MESSAGE_LENGTH 1024

int clients[MAX_CLIENTS];
int num_clients = 0;

void* handle_client(void* arg) {
    int client_socket = *(int*) arg;
    char message[MAX_MESSAGE_LENGTH];

    while (1) {
        memset(message, 0, MAX_MESSAGE_LENGTH);
        recv(client_socket, message, MAX_MESSAGE_LENGTH, 0);
        printf("Client %d: %s\n", client_socket, message);
        broadcast(client_socket, message);
    }

    close(client_socket);
    return NULL;
}

void broadcast(int sender, char* message) {
    for (int i = 0; i < num_clients; i++) {
        if (clients[i]!= sender) {
            send(clients[i], message, strlen(message), 0);
        }
    }
}

int main() {
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    bind(server_socket, (struct sockaddr*) &server_addr, sizeof(server_addr));

    listen(server_socket, 10);

    printf("Server started on port 8080\n");

    while (1) {
        int client_socket = accept(server_socket, NULL, NULL);
        if (num_clients >= MAX_CLIENTS) {
            send(client_socket, "Server is full!", strlen("Server is full!"), 0);
            close(client_socket);
        } else {
            clients[num_clients++] = client_socket;
            pthread_t thread;
            pthread_create(&thread, NULL, handle_client, (void*) &client_socket);
        }
    }

    return 0;
}