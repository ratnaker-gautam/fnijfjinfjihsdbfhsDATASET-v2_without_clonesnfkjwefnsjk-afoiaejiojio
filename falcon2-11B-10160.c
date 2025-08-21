//Falcon2-11B DATASET v1.0 Category: Chat server ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <pthread.h>

int num_clients;
int listening_socket;
pthread_t clients[10];
int clients_running[10];
struct sockaddr_in client_addresses[10];
int client_addresses_size;

void *client_handler(void *arg) {
    int client_socket = *(int *)arg;
    char buffer[1024];
    while (1) {
        if (read(client_socket, buffer, 1024) < 0) {
            perror("read");
            break;
        }
        printf("Client %d: %s\n", num_clients, buffer);
        if (strcmp(buffer, "quit") == 0) {
            break;
        }
        write(client_socket, buffer, strlen(buffer));
        num_clients++;
    }
    close(client_socket);
    num_clients--;
    clients_running[num_clients] = 0;
    pthread_exit(NULL);
}

int main() {
    int server_socket;
    int client_socket;
    int addrlen;
    int i;
    char buffer[1024];

    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in address;
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(8000);

    if (bind(server_socket, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    if (listen(server_socket, 10) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    for (i = 0; i < 10; i++) {
        client_socket = accept(server_socket, (struct sockaddr *)&client_addresses[i], &addrlen);
        if (client_socket < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }
        printf("New client %d connected\n", i);
        pthread_create(&clients[i], NULL, client_handler, (void *)&client_socket);
    }

    while (1) {
        memset(buffer, 0, sizeof(buffer));
        read(server_socket, buffer, sizeof(buffer));
        if (strcmp(buffer, "quit") == 0) {
            break;
        }
        for (i = 0; i < num_clients; i++) {
            if (clients_running[i]) {
                write(client_socket, buffer, strlen(buffer));
            }
        }
    }

    for (i = 0; i < num_clients; i++) {
        if (clients_running[i]) {
            pthread_join(clients[i], NULL);
        }
    }

    close(server_socket);
    return 0;
}