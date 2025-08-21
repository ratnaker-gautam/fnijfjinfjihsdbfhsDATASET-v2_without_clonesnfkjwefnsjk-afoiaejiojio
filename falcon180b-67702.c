//Falcon-180B DATASET v1.0 Category: Firewall ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <pthread.h>

#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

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

        printf("Received message from %s:%d: %s\n", client->ip, client->port, buffer);
    }

    close(client->sock);
    num_clients--;
}

void accept_connections() {
    int server_sock = socket(AF_INET, SOCK_STREAM, 0);

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    bind(server_sock, (struct sockaddr *) &server_addr, sizeof(server_addr));
    listen(server_sock, 10);

    printf("Server is listening on port 8080...\n");

    while (1) {
        struct sockaddr_in client_addr;
        socklen_t addr_size = sizeof(client_addr);
        int client_sock = accept(server_sock, (struct sockaddr *) &client_addr, &addr_size);

        if (client_sock == -1) {
            printf("Error accepting connection\n");
            continue;
        }

        inet_ntop(AF_INET, &client_addr.sin_addr, clients[num_clients].ip, sizeof(clients[num_clients].ip));
        clients[num_clients].port = ntohs(client_addr.sin_port);
        clients[num_clients].sock = client_sock;

        num_clients++;

        pthread_t thread_id;
        pthread_create(&thread_id, NULL, handle_client, &clients[num_clients - 1]);
    }
}

int main() {
    accept_connections();

    return 0;
}