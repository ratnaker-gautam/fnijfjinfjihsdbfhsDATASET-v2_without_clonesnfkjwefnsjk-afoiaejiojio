//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>
#include <pthread.h>

#define TRUE 1
#define FALSE 0
#define PORT 8888
#define BACKLOG 10
#define MAX_CLIENTS 10

int listen_socket;
int client_sockets[MAX_CLIENTS];
int num_clients = 0;

void *handle_client(void *socket_desc) {
    char buffer[1024];
    int bytes_received;
    char *message = "Welcome to the server!\r\n";

    while (TRUE) {
        bytes_received = recv(socket_desc, buffer, sizeof(buffer), 0);

        if (bytes_received <= 0) {
            break;
        }

        printf("Client %d sent: %s", socket_desc, buffer);

        send(socket_desc, message, strlen(message), 0);
    }

    close(socket_desc);
    pthread_exit(NULL);
}

int main() {
    int opt = TRUE;
    struct sockaddr_in server_addr;
    int server_socket;
    int client_socket;
    int addrlen = sizeof(struct sockaddr_in);
    pthread_t threads[MAX_CLIENTS];

    if ((listen_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        printf("socket failed");
        exit(1);
    }

    if (setsockopt(listen_socket, SOL_SOCKET, SO_REUSEADDR, (char *)&opt, sizeof(opt))) {
        printf("setsockopt");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(listen_socket, (struct sockaddr *)&server_addr, sizeof(struct sockaddr)) < 0) {
        printf("bind failed");
        exit(1);
    }

    if (listen(listen_socket, BACKLOG) < 0) {
        printf("listen");
        exit(1);
    }

    while (TRUE) {
        if ((client_socket = accept(listen_socket, (struct sockaddr *)&server_addr, (socklen_t*)&addrlen)) < 0) {
            printf("accept");
            exit(1);
        }

        printf("New client connected\n");

        if (num_clients >= MAX_CLIENTS) {
            printf("Server is full. Closing connection.\n");
            close(client_socket);
            continue;
        }

        client_sockets[num_clients] = client_socket;
        num_clients++;

        pthread_create(&threads[num_clients - 1], NULL, handle_client, (void *)client_socket);
    }

    return 0;
}