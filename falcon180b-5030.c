//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/time.h>
#include <pthread.h>

#define MAX_CLIENTS 10
#define PORT 8080
#define BACKLOG 5

int listen_socket;
int client_sockets[MAX_CLIENTS];
int num_clients = 0;

void *handle_client(void *arg) {
    int client_socket = *(int *) arg;
    char buffer[1024];

    while(1) {
        memset(buffer, 0, sizeof(buffer));
        if(recv(client_socket, buffer, sizeof(buffer), 0) <= 0) {
            close(client_socket);
            client_sockets[num_clients--] = -1;
            break;
        }
        printf("Client %d sent message: %s\n", client_socket, buffer);
    }
}

int main() {
    int opt = 1;
    int listener;
    struct sockaddr_in server_addr;
    struct sockaddr_in client_addr;
    socklen_t client_size;
    int new_socket;
    int activity;
    pthread_t threads[MAX_CLIENTS];

    if((listen_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    if(setsockopt(listen_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if(bind(listen_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    if(listen(listen_socket, BACKLOG) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    printf("Server is listening on port %d\n", PORT);

    while(1) {
        client_size = sizeof(client_addr);
        if((new_socket = accept(listen_socket, (struct sockaddr *)&client_addr, &client_size)) < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        if(num_clients >= MAX_CLIENTS) {
            send(new_socket, "Server is full. Please try again later.\n", strlen("Server is full. Please try again later.\n"), 0);
            close(new_socket);
        } else {
            client_sockets[num_clients++] = new_socket;
            printf("Client %d connected\n", new_socket);

            pthread_create(&threads[num_clients - 1], NULL, handle_client, (void *)&new_socket);
        }
    }

    return 0;
}