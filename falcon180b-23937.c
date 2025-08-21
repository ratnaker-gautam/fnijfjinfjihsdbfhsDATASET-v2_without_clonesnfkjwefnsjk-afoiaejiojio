//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <pthread.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define SERVER_PORT 8080
#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

struct client_info {
    int sock;
    char name[50];
    char ip[20];
    time_t login_time;
};

struct client_info clients[MAX_CLIENTS];
int num_clients = 0;

void *handle_client(void *arg) {
    int client_sock = *(int *) arg;
    char buffer[BUFFER_SIZE];

    while (1) {
        memset(buffer, 0, BUFFER_SIZE);
        int bytes_received = recv(client_sock, buffer, BUFFER_SIZE, 0);

        if (bytes_received <= 0) {
            break;
        }

        printf("%s: %s\n", clients[client_sock].name, buffer);
    }

    close(client_sock);

    return NULL;
}

void broadcast(int sender_sock, char *message) {
    for (int i = 0; i < num_clients; i++) {
        if (clients[i].sock!= sender_sock) {
            send(clients[i].sock, message, strlen(message), 0);
        }
    }
}

int main() {
    int server_sock = socket(AF_INET, SOCK_STREAM, 0);

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    bind(server_sock, (struct sockaddr *) &server_addr, sizeof(server_addr));
    listen(server_sock, 10);

    printf("Server started on port %d\n", SERVER_PORT);

    while (1) {
        struct sockaddr_in client_addr;
        socklen_t client_addr_size = sizeof(client_addr);
        int client_sock = accept(server_sock, (struct sockaddr *) &client_addr, &client_addr_size);

        if (num_clients >= MAX_CLIENTS) {
            send(client_sock, "Server full\n", 11, 0);
            close(client_sock);
            continue;
        }

        getpeername(client_sock, (struct sockaddr *) &client_addr, &client_addr_size);
        inet_ntop(AF_INET, &client_addr.sin_addr, clients[num_clients].ip, 20);

        strcpy(clients[num_clients].name, "Client");
        clients[num_clients].sock = client_sock;
        clients[num_clients].login_time = time(NULL);
        num_clients++;

        pthread_t thread_id;
        pthread_create(&thread_id, NULL, handle_client, (void *) &client_sock);

        printf("%s joined the server\n", clients[num_clients-1].name);
    }

    return 0;
}