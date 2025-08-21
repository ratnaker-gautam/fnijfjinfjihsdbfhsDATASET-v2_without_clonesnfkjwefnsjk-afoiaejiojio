//Falcon-180B DATASET v1.0 Category: Dice Roller ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <pthread.h>

#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

int clients[MAX_CLIENTS];
int num_clients = 0;
int server_socket;
int port = 8080;

void *handle_client(void *socket_desc);

int main() {
    int opt = 1;
    int addrlen;
    struct sockaddr_in server_addr;
    struct sockaddr_in client_addr;

    setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt));

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(port);

    bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr));

    listen(server_socket, 3);

    printf("Server is listening on port %d\n", port);

    while (1) {
        addrlen = sizeof(client_addr);
        clients[num_clients] = accept(server_socket, (struct sockaddr *)&client_addr, (socklen_t*)&addrlen);
        if (clients[num_clients] < 0) {
            printf("Error on accept\n");
            exit(1);
        }
        num_clients++;
        pthread_t thread_id;
        pthread_create(&thread_id, NULL, handle_client, (void*)&clients[num_clients-1]);
    }

    return 0;
}

void *handle_client(void *socket_desc) {
    int sock = *((int*)socket_desc);
    char buffer[BUFFER_SIZE];

    while (1) {
        memset(buffer, 0, BUFFER_SIZE);
        int bytes_received = recv(sock, buffer, BUFFER_SIZE, 0);
        if (bytes_received <= 0) {
            printf("Client disconnected\n");
            close(sock);
            pthread_exit(NULL);
        }
        printf("Received message: %s\n", buffer);
        send(sock, "ACK", strlen("ACK"), 0);
    }

    return NULL;
}