//Falcon-180B DATASET v1.0 Category: Recursive ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <pthread.h>

#define MAX_CLIENTS 10
#define PORT 8080

int clients[MAX_CLIENTS][2];
int num_clients = 0;

void *handle_client(void *client_socket) {
    char buffer[1024];
    int bytes_received;
    int client_socket_copy = *((int *) client_socket);

    while ((bytes_received = recv(client_socket_copy, buffer, sizeof(buffer), 0)) > 0) {
        printf("Client %d sent: %s\n", client_socket_copy, buffer);
        for (int i = 0; i < num_clients; i++) {
            if (i!= client_socket_copy) {
                send(clients[i][0], buffer, sizeof(buffer), 0);
            }
        }
    }

    close(client_socket_copy);
    return NULL;
}

int main() {
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    bind(server_socket, (struct sockaddr *) &server_addr, sizeof(server_addr));
    listen(server_socket, 3);

    printf("Server started on port %d\n", PORT);

    while (1) {
        int client_socket = accept(server_socket, NULL, NULL);
        if (num_clients >= MAX_CLIENTS) {
            printf("Maximum number of clients reached\n");
            close(client_socket);
        } else {
            clients[num_clients][0] = client_socket;
            clients[num_clients][1] = client_socket;
            num_clients++;
            pthread_t thread_id;
            pthread_create(&thread_id, NULL, handle_client, (void *) &clients[num_clients - 1][0]);
        }
    }

    return 0;
}