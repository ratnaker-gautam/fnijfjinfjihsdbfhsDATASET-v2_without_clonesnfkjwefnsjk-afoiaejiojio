//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <pthread.h>

#define TRUE 1
#define FALSE 0
#define PORT 8080
#define BACKLOG 10
#define MAX_CLIENTS 10
#define MAX_REQUEST_SIZE 1024

typedef struct client_data {
    int sock;
    char ip[16];
    char request[MAX_REQUEST_SIZE];
} client_data;

client_data clients[MAX_CLIENTS];
int num_clients = 0;

void *handle_client(void *arg) {
    int client_sock = *(int *) arg;
    char response[2048];
    sprintf(response, "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\nContent-Length: %d\r\n\r\n", strlen("Hello, World!"));
    send(client_sock, response, strlen(response), 0);
    close(client_sock);
}

void accept_connection(int sock) {
    socklen_t addr_size;
    struct sockaddr_in client_addr;
    int client_sock;

    addr_size = sizeof(client_addr);
    client_sock = accept(sock, (struct sockaddr *) &client_addr, &addr_size);

    if (client_sock == -1) {
        perror("accept");
        return;
    }

    inet_ntop(AF_INET, &client_addr.sin_addr, clients[num_clients].ip, 16);
    strncpy(clients[num_clients].request, "", MAX_REQUEST_SIZE);
    clients[num_clients].sock = client_sock;
    num_clients++;

    pthread_t thread_id;
    pthread_create(&thread_id, NULL, handle_client, (void *) &client_sock);
}

int main() {
    int server_sock;
    struct sockaddr_in server_addr;

    if ((server_sock = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(server_sock, (struct sockaddr *) &server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        exit(1);
    }

    if (listen(server_sock, BACKLOG) == -1) {
        perror("listen");
        exit(1);
    }

    printf("Server started on port %d\n", PORT);

    while (TRUE) {
        accept_connection(server_sock);
    }

    return 0;
}