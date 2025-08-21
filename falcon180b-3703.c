//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <pthread.h>

#define BUFFER_SIZE 1024
#define MAX_CLIENTS 10

typedef struct {
    int sock;
    char ip[16];
    int port;
} client_t;

client_t clients[MAX_CLIENTS];
int num_clients = 0;

void *handle_client(void *arg) {
    client_t *client = (client_t *) arg;
    char buffer[BUFFER_SIZE];

    while (1) {
        memset(buffer, 0, BUFFER_SIZE);
        int bytes_received = recv(client->sock, buffer, BUFFER_SIZE, 0);

        if (bytes_received <= 0) {
            break;
        }

        printf("Client %s:%d sent: %s\n", client->ip, client->port, buffer);

        for (int i = 0; i < num_clients; i++) {
            if (i!= client - clients) {
                send(clients[i].sock, buffer, strlen(buffer), 0);
            }
        }
    }

    close(client->sock);

    printf("Client %s:%d disconnected\n", client->ip, client->port);

    pthread_exit(0);
}

int main() {
    int server_sock = socket(AF_INET, SOCK_STREAM, 0);

    if (server_sock == -1) {
        printf("Error creating socket\n");
        return 1;
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    inet_pton(AF_INET, "0.0.0.0", &server_addr.sin_addr);

    if (bind(server_sock, (struct sockaddr *) &server_addr, sizeof(server_addr)) == -1) {
        printf("Error binding socket\n");
        return 1;
    }

    if (listen(server_sock, MAX_CLIENTS) == -1) {
        printf("Error listening on socket\n");
        return 1;
    }

    printf("Server started on port 8080\n");

    while (1) {
        socklen_t addr_size = sizeof(struct sockaddr_in);
        int new_client = accept(server_sock, (struct sockaddr *) &clients[num_clients].ip, &addr_size);

        if (new_client == -1) {
            printf("Error accepting connection\n");
            continue;
        }

        clients[num_clients].sock = new_client;
        clients[num_clients].port = ntohs(server_addr.sin_port);
        inet_ntop(AF_INET, &clients[num_clients].ip, clients[num_clients].ip, sizeof(clients[num_clients].ip));

        printf("Client %s:%d connected\n", clients[num_clients].ip, clients[num_clients].port);

        num_clients++;

        pthread_t thread_id;
        pthread_create(&thread_id, NULL, handle_client, &clients[num_clients - 1]);
    }

    close(server_sock);

    return 0;
}