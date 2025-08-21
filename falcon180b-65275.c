//Falcon-180B DATASET v1.0 Category: Chat server ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <pthread.h>

#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

int clients[MAX_CLIENTS][2];
int client_count = 0;

void *handle_client(void *arg) {
    int client_socket = *(int *) arg;
    char buffer[BUFFER_SIZE];

    while (1) {
        memset(buffer, 0, BUFFER_SIZE);
        int bytes_received = recv(client_socket, buffer, BUFFER_SIZE, 0);

        if (bytes_received <= 0) {
            break;
        }

        char *message = strtok(buffer, "\n");
        while (message!= NULL) {
            printf("Client %d: %s", client_socket, message);
            send(client_socket, message, strlen(message), 0);
            send(client_socket, "\n", 1, 0);

            message = strtok(NULL, "\n");
        }
    }

    close(client_socket);
    return NULL;
}

int main() {
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(3000);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    bind(server_socket, (struct sockaddr *) &server_addr, sizeof(server_addr));
    listen(server_socket, 3);

    printf("Server started on port 3000\n");

    while (1) {
        int client_socket = accept(server_socket, NULL, NULL);

        if (client_count >= MAX_CLIENTS) {
            send(client_socket, "Server is full\n", 16, 0);
            close(client_socket);
            continue;
        }

        clients[client_count][0] = client_socket;
        clients[client_count][1] = client_count;
        client_count++;

        pthread_t thread_id;
        pthread_create(&thread_id, NULL, handle_client, &clients[client_count - 1][0]);
    }

    return 0;
}