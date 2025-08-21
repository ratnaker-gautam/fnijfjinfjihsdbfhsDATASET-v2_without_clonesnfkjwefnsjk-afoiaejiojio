//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <pthread.h>

#define MAX_CLIENTS 10
#define TRUE 1
#define FALSE 0
#define PORT 8080
#define BACKLOG 5
#define BUFFER_SIZE 1024

int server_socket;
int client_sockets[MAX_CLIENTS];
int num_clients = 0;
int clients_connected = FALSE;

void *server_thread(void *arg);
void accept_connections();
void send_message(int client_socket, char *message);
void broadcast_message(char *message);

int main() {
    int opt = TRUE;
    struct sockaddr_in server_addr;
    pthread_t thread_id;

    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        printf("Error creating socket\n");
        exit(1);
    }

    if (setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, (char *)&opt, sizeof(opt))) {
        printf("Error setting socket option\n");
        exit(1);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        printf("Error binding socket\n");
        exit(1);
    }

    if (listen(server_socket, BACKLOG) < 0) {
        printf("Error listening on socket\n");
        exit(1);
    }

    printf("Server started on port %d\n", PORT);

    accept_connections();

    pthread_create(&thread_id, NULL, server_thread, NULL);
    pthread_join(thread_id, NULL);

    return 0;
}

void *server_thread(void *arg) {
    char message[BUFFER_SIZE];

    while (TRUE) {
        memset(message, 0, BUFFER_SIZE);
        read(0, message, BUFFER_SIZE);

        broadcast_message(message);
    }
}

void accept_connections() {
    struct sockaddr_in client_addr;
    socklen_t addr_size = sizeof(client_addr);

    while (TRUE) {
        if (num_clients >= MAX_CLIENTS) {
            send_message(0, "Server is full. Please try again later.\n");
            continue;
        }

        if ((client_sockets[num_clients] = accept(server_socket, (struct sockaddr *)&client_addr, &addr_size)) < 0) {
            printf("Error accepting connection\n");
            continue;
        }

        if (clients_connected == FALSE) {
            clients_connected = TRUE;
            send_message(0, "Server is ready to receive messages.\n");
        }

        num_clients++;
    }
}

void send_message(int client_socket, char *message) {
    send(client_socket, message, strlen(message), 0);
}

void broadcast_message(char *message) {
    for (int i = 0; i < num_clients; i++) {
        if (client_sockets[i] > 0) {
            send_message(client_sockets[i], message);
        }
    }
}