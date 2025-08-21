//Falcon-180B DATASET v1.0 Category: Chat server ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <time.h>
#include <pthread.h>

#define MAX_CLIENTS 10
#define MAX_MSG_SIZE 1024

typedef struct {
    int sock;
    struct sockaddr_in addr;
    char name[20];
    int room;
} client_t;

client_t clients[MAX_CLIENTS];
int num_clients = 0;
int max_clients = MAX_CLIENTS;

pthread_mutex_t clients_mutex = PTHREAD_MUTEX_INITIALIZER;

void *handle_client(void *arg) {
    int client_sock = *(int *) arg;
    char msg[MAX_MSG_SIZE];

    while (1) {
        memset(msg, 0, MAX_MSG_SIZE);
        int len = recv(client_sock, msg, MAX_MSG_SIZE, 0);

        if (len <= 0) {
            break;
        }

        send_all(client_sock, msg);
    }

    close(client_sock);

    pthread_mutex_lock(&clients_mutex);
    for (int i = 0; i < num_clients; i++) {
        if (clients[i].sock == client_sock) {
            clients[i].sock = -1;
            break;
        }
    }
    num_clients--;
    pthread_mutex_unlock(&clients_mutex);
}

void send_all(int sock, char *msg) {
    pthread_mutex_lock(&clients_mutex);
    for (int i = 0; i < num_clients; i++) {
        if (clients[i].sock!= -1) {
            send(clients[i].sock, msg, strlen(msg), 0);
        }
    }
    pthread_mutex_unlock(&clients_mutex);
}

int main() {
    int server_sock = socket(AF_INET, SOCK_STREAM, 0);

    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(12345);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    bind(server_sock, (struct sockaddr *) &server_addr, sizeof(server_addr));

    listen(server_sock, 5);

    printf("Chat server is running on port 12345\n");

    while (1) {
        client_t new_client;
        socklen_t addr_size = sizeof(new_client.addr);

        int client_sock = accept(server_sock, (struct sockaddr *) &new_client.addr, &addr_size);

        if (client_sock == -1) {
            printf("Error accepting connection: %s\n", strerror(errno));
            continue;
        }

        new_client.sock = client_sock;
        strcpy(new_client.name, inet_ntoa(new_client.addr.sin_addr));
        new_client.room = 0;

        pthread_t thread_id;
        pthread_create(&thread_id, NULL, handle_client, (void *) &client_sock);
    }

    close(server_sock);

    return 0;
}