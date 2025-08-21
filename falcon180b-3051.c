//Falcon-180B DATASET v1.0 Category: Chat server ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <pthread.h>

#define MAX_CLIENTS 10
#define MAX_MSG_SIZE 1024

int clients[MAX_CLIENTS];
int client_count;

void *handle_client(void *arg) {
    int client_socket = *(int *) arg;
    char buffer[MAX_MSG_SIZE];
    while(1) {
        memset(buffer, 0, MAX_MSG_SIZE);
        int bytes_received = recv(client_socket, buffer, MAX_MSG_SIZE, 0);
        if(bytes_received <= 0) {
            break;
        }
        printf("Client %d sent message: %s", client_socket, buffer);
        send(client_socket, buffer, strlen(buffer), 0);
    }
    close(client_socket);
    return NULL;
}

void accept_clients() {
    while(1) {
        int server_socket = socket(AF_INET, SOCK_STREAM, 0);
        if(server_socket == -1) {
            printf("Error creating socket.\n");
            exit(1);
        }
        struct sockaddr_in server_addr;
        memset(&server_addr, 0, sizeof(server_addr));
        server_addr.sin_family = AF_INET;
        server_addr.sin_port = htons(8080);
        server_addr.sin_addr.s_addr = INADDR_ANY;
        if(bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
            printf("Error binding socket.\n");
            exit(1);
        }
        if(listen(server_socket, 10) == -1) {
            printf("Error listening on socket.\n");
            exit(1);
        }
        while(client_count < MAX_CLIENTS) {
            int client_socket = accept(server_socket, NULL, NULL);
            if(client_socket == -1) {
                printf("Error accepting client.\n");
                exit(1);
            }
            printf("Client %d connected.\n", client_socket);
            clients[client_count] = client_socket;
            client_count++;
            pthread_t thread_id;
            pthread_create(&thread_id, NULL, handle_client, (void *)&clients[client_count - 1]);
        }
        usleep(10000);
    }
}

int main() {
    accept_clients();
    return 0;
}