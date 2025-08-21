//Falcon-180B DATASET v1.0 Category: Wireless Network Scanner ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <net/if.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <pthread.h>

#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

typedef struct client {
    int sock;
    char ip[INET_ADDRSTRLEN];
    int port;
} client_t;

client_t clients[MAX_CLIENTS];
int num_clients = 0;

void *handle_client(void *arg) {
    int client_sock = *(int *) arg;
    char buffer[BUFFER_SIZE];

    while (1) {
        memset(buffer, 0, BUFFER_SIZE);
        int bytes_received = recv(client_sock, buffer, BUFFER_SIZE, 0);

        if (bytes_received <= 0) {
            close(client_sock);
            pthread_exit(0);
        }

        send(client_sock, buffer, strlen(buffer), 0);
    }

    return NULL;
}

void broadcast(int sock, char *message) {
    for (int i = 0; i < num_clients; i++) {
        if (clients[i].sock!= sock) {
            send(clients[i].sock, message, strlen(message), 0);
        }
    }
}

int main() {
    int server_sock = socket(AF_INET, SOCK_DGRAM, 0);

    if (server_sock == -1) {
        printf("Error creating socket\n");
        return 1;
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(12345);
    inet_pton(AF_INET, "0.0.0.0", &server_addr.sin_addr);

    if (bind(server_sock, (struct sockaddr *) &server_addr, sizeof(server_addr)) == -1) {
        printf("Error binding socket\n");
        return 1;
    }

    char buffer[BUFFER_SIZE];

    while (1) {
        memset(buffer, 0, BUFFER_SIZE);
        int bytes_received = recv(server_sock, buffer, BUFFER_SIZE, 0);

        if (bytes_received <= 0) {
            printf("Error receiving data\n");
            return 1;
        }

        broadcast(server_sock, buffer);
    }

    close(server_sock);
    return 0;
}