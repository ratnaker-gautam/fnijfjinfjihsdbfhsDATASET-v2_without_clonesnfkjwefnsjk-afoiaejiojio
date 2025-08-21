//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <pthread.h>

#define MAX_CLIENTS 10
#define PORT 8080
#define BUFFER_SIZE 1024

struct client {
    int sock;
    char ip[16];
    char name[32];
};

void *handle_client(void *arg) {
    struct client *client = (struct client *) arg;
    char buffer[BUFFER_SIZE];
    while (1) {
        memset(buffer, 0, BUFFER_SIZE);
        int len = recv(client->sock, buffer, BUFFER_SIZE, 0);
        if (len <= 0) {
            break;
        }
        printf("%s: %s\n", client->name, buffer);
        send(client->sock, buffer, strlen(buffer), 0);
    }
    close(client->sock);
    return NULL;
}

int main() {
    int server_sock = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    bind(server_sock, (struct sockaddr *) &server_addr, sizeof(server_addr));
    listen(server_sock, 10);

    struct client clients[MAX_CLIENTS];
    int num_clients = 0;

    while (1) {
        struct sockaddr_in client_addr;
        socklen_t addr_len = sizeof(client_addr);
        int client_sock = accept(server_sock, (struct sockaddr *) &client_addr, &addr_len);
        if (num_clients >= MAX_CLIENTS) {
            send(client_sock, "Server is full.\n", strlen("Server is full.\n"), 0);
            close(client_sock);
            continue;
        }
        inet_ntop(AF_INET, &client_addr.sin_addr, clients[num_clients].ip, sizeof(clients[num_clients].ip));
        sprintf(clients[num_clients].name, "Client %d", num_clients + 1);
        clients[num_clients].sock = client_sock;
        num_clients++;
        pthread_t thread_id;
        pthread_create(&thread_id, NULL, handle_client, &clients[num_clients - 1]);
    }

    return 0;
}