//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CLIENTS 10
#define MAX_MESSAGE_LENGTH 100

typedef struct {
    int socket;
    char name[MAX_MESSAGE_LENGTH];
} client_t;

client_t clients[MAX_CLIENTS];
int num_clients = 0;

pthread_mutex_t lock;

void send_message(char *message, int length) {
    for (int i = 0; i < num_clients; i++) {
        send(clients[i].socket, message, length, 0);
    }
}

void *handle_client(void *arg) {
    int socket = *(int *)arg;
    char message[MAX_MESSAGE_LENGTH];
    int length;

    while ((length = recv(socket, message, MAX_MESSAGE_LENGTH, 0)) > 0) {
        pthread_mutex_lock(&lock);
        printf("%s: %s\n", clients[socket].name, message);
        send_message(message, length);
        pthread_mutex_unlock(&lock);
    }

    close(socket);

    for (int i = 0; i < num_clients; i++) {
        if (clients[i].socket == socket) {
            clients[i] = clients[num_clients - 1];
            num_clients--;
            break;
        }
    }

    return NULL;
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_address, client_address;
    socklen_t client_address_length;
    pthread_t thread;

    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("socket");
        exit(1);
    }

    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(8080);
    server_address.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) == -1) {
        perror("bind");
        exit(1);
    }

    if (listen(server_socket, 5) == -1) {
        perror("listen");
        exit(1);
    }

    pthread_mutex_init(&lock, NULL);

    while (1) {
        client_socket = accept(server_socket, (struct sockaddr *)&client_address, &client_address_length);
        if (client_socket == -1) {
            perror("accept");
            continue;
        }

        if (num_clients == MAX_CLIENTS) {
            send(client_socket, "Server is full", 14, 0);
            close(client_socket);
            continue;
        }

        recv(client_socket, clients[num_clients].name, MAX_MESSAGE_LENGTH, 0);
        clients[num_clients].socket = client_socket;
        num_clients++;

        pthread_create(&thread, NULL, handle_client, &client_socket);
    }

    close(server_socket);

    return 0;
}