//Falcon-180B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <pthread.h>

#define MAX_CLIENTS 10
#define MAX_DATA_SIZE 1024

typedef struct client_info {
    int sock;
    char ip[INET6_ADDRSTRLEN];
    int port;
    char username[64];
} client_info;

client_info clients[MAX_CLIENTS];
int num_clients = 0;

void *handle_client(void *arg) {
    client_info *client = (client_info *) arg;
    char buffer[MAX_DATA_SIZE];
    int bytes_received;

    while ((bytes_received = recv(client->sock, buffer, MAX_DATA_SIZE, 0)) > 0) {
        buffer[bytes_received] = '\0';
        printf("Client %s:%d sent message: %s\n", client->ip, client->port, buffer);
    }

    close(client->sock);
    num_clients--;
}

int main() {
    int server_sock, new_sock;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_size;
    char buffer[MAX_DATA_SIZE];
    int bytes_received;
    pthread_t threads[MAX_CLIENTS];

    memset(clients, 0, sizeof(clients));

    if ((server_sock = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(server_sock, (struct sockaddr *) &server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    if (listen(server_sock, MAX_CLIENTS) == -1) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    while (1) {
        addr_size = sizeof(client_addr);
        if ((new_sock = accept(server_sock, (struct sockaddr *) &client_addr, &addr_size)) == -1) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        if (num_clients >= MAX_CLIENTS) {
            send(new_sock, "Server is full. Please try again later.\n", strlen("Server is full. Please try again later.\n"), 0);
            close(new_sock);
            continue;
        }

        memset(&clients[num_clients], 0, sizeof(client_info));
        inet_ntop(AF_INET, &client_addr.sin_addr, clients[num_clients].ip, INET6_ADDRSTRLEN);
        clients[num_clients].port = ntohs(client_addr.sin_port);
        strcpy(clients[num_clients].username, "Client");

        if (pthread_create(&threads[num_clients], NULL, handle_client, &clients[num_clients])!= 0) {
            perror("pthread_create");
            exit(EXIT_FAILURE);
        }

        num_clients++;
    }

    return 0;
}