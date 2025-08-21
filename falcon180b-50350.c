//Falcon-180B DATASET v1.0 Category: Chat server ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <pthread.h>

#define MAX_CLIENTS 100
#define PORT 8080
#define BACKLOG 10

int server_socket, new_socket;
struct sockaddr_in server_addr, client_addr;
int addrlen = sizeof(client_addr);
int client_sockets[MAX_CLIENTS];
int num_clients = 0;

void *thread_routine(void *arg) {
    int client_socket = *(int *) arg;
    char buffer[1024];
    while (1) {
        memset(buffer, 0, sizeof(buffer));
        int bytes_received = recv(client_socket, buffer, sizeof(buffer), 0);
        if (bytes_received <= 0) {
            break;
        }
        send(client_socket, buffer, bytes_received, 0);
    }
    close(client_socket);
    return NULL;
}

int main() {
    int opt = 1;
    setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
    while (1) {
        memset(&server_addr, 0, sizeof(server_addr));
        server_addr.sin_family = AF_INET;
        server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
        server_addr.sin_port = htons(PORT);
        if (bind(server_socket, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
            printf("Error binding socket\n");
            exit(1);
        }
        if (listen(server_socket, BACKLOG) < 0) {
            printf("Error listening on socket\n");
            exit(1);
        }
        printf("Server listening on port %d\n", PORT);
        while (num_clients < MAX_CLIENTS) {
            socklen_t client_len = sizeof(client_addr);
            new_socket = accept(server_socket, (struct sockaddr *) &client_addr, &client_len);
            if (new_socket < 0) {
                printf("Error accepting connection\n");
                exit(1);
            }
            client_sockets[num_clients] = new_socket;
            printf("New client connected: %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));
            num_clients++;
            pthread_t thread_id;
            pthread_create(&thread_id, NULL, thread_routine, (void *) &new_socket);
        }
    }
    return 0;
}