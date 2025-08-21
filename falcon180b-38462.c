//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <pthread.h>

#define TRUE 1
#define FALSE 0
#define DEBUG TRUE
#define MAX_CLIENTS 5
#define SERVER_PORT 8080
#define BUFFER_SIZE 1024

typedef struct {
    int id;
    int sock;
    char ip[16];
    char name[32];
    int state;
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
            break;
        }

        if (DEBUG) {
            printf("Received: %s\n", buffer);
        }

        char *command = strtok(buffer, " ");

        if (strcmp(command, "ID") == 0) {
            strcpy(clients[num_clients].name, strtok(NULL, " "));
            clients[num_clients].id = num_clients;
            num_clients++;
        } else if (strcmp(command, "STATE") == 0) {
            int state = atoi(strtok(NULL, " "));
            for (int i = 0; i < num_clients; i++) {
                if (clients[i].id == state) {
                    clients[i].state = state;
                }
            }
        }
    }

    close(client_sock);
    return NULL;
}

int main() {
    int server_sock = socket(AF_INET, SOCK_STREAM, 0);

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    bind(server_sock, (struct sockaddr *) &server_addr, sizeof(server_addr));
    listen(server_sock, MAX_CLIENTS);

    printf("Server started on port %d\n", SERVER_PORT);

    while (1) {
        struct sockaddr_in client_addr;
        socklen_t addr_size = sizeof(client_addr);
        int client_sock = accept(server_sock, (struct sockaddr *) &client_addr, &addr_size);

        if (num_clients >= MAX_CLIENTS) {
            close(client_sock);
            continue;
        }

        clients[num_clients].id = num_clients;
        clients[num_clients].sock = client_sock;
        inet_ntop(AF_INET, &client_addr.sin_addr, clients[num_clients].ip, 16);
        strcpy(clients[num_clients].name, "Client");
        num_clients++;

        pthread_t thread_id;
        pthread_create(&thread_id, NULL, handle_client, (void *) &client_sock);
    }

    return 0;
}