//Falcon-180B DATASET v1.0 Category: Chat server ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>
#include <errno.h>
#include <limits.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define TRUE 1
#define FALSE 0
#define PORT 8080
#define BACKLOG 10
#define MAX_CLIENTS 50
#define BUFFER_SIZE 1024

int clients[MAX_CLIENTS];
int num_clients = 0;

void *thread(void *socket_desc);

int main(int argc, int *argv) {
    int opt = TRUE;
    int master_socket = 0;
    struct sockaddr_in server_addr;
    int addrlen = sizeof(server_addr);

    if ((master_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    if (setsockopt(master_socket, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(master_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(master_socket, BACKLOG) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    printf("Server is listening on port %d\n", PORT);

    while (TRUE) {
        socklen_t client_size = sizeof(struct sockaddr_in);
        int client_socket = accept(master_socket, (struct sockaddr *)&server_addr, &client_size);

        if (client_socket < 0) {
            perror("accept");
        } else {
            int i;
            for (i = 0; i < MAX_CLIENTS; i++) {
                if (clients[i] == 0) {
                    clients[i] = client_socket;
                    num_clients++;
                    break;
                }
            }

            if (i == MAX_CLIENTS) {
                close(client_socket);
                printf("Maximum clients reached\n");
            }
        }
    }

    close(master_socket);
    return 0;
}

void broadcast(int sender_socket, char *message) {
    int i;
    for (i = 0; i < num_clients; i++) {
        if (clients[i]!= sender_socket) {
            send(clients[i], message, strlen(message), 0);
        }
    }
}

void *thread(void *socket_desc) {
    int sock = *((int *) socket_desc);
    char buffer[BUFFER_SIZE];

    while (TRUE) {
        memset(buffer, 0, BUFFER_SIZE);
        int bytes_received = recv(sock, buffer, BUFFER_SIZE, 0);

        if (bytes_received <= 0) {
            close(sock);
            return NULL;
        }

        broadcast(sock, buffer);
    }

    return NULL;
}