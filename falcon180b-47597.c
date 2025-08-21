//Falcon-180B DATASET v1.0 Category: Chat server ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <pthread.h>

#define TRUE 1
#define FALSE 0
#define PORT 8080
#define BACKLOG 10
#define MAX_CLIENTS 100
#define MAX_LINE 1024

int clients[MAX_CLIENTS];
int num_clients = 0;
int max_clients = 0;

void *handle_client(void *arg);
void broadcast_message(int sender_socket, char *message);
void send_message(int socket, char *message);

int main() {
    int server_socket, new_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_size;
    char *message;

    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        printf("Error creating socket\n");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        printf("Error binding socket\n");
        exit(1);
    }

    if (listen(server_socket, BACKLOG) < 0) {
        printf("Error listening on socket\n");
        exit(1);
    }

    max_clients = MAX_CLIENTS;
    printf("Chat server started on port %d\n", PORT);

    while (TRUE) {
        addr_size = sizeof(client_addr);
        if ((new_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addr_size)) < 0) {
            printf("Error accepting connection\n");
            continue;
        }

        if (num_clients >= max_clients) {
            send(new_socket, "Server is full. Please try again later.\n", strlen("Server is full. Please try again later.\n"), 0);
            close(new_socket);
            continue;
        }

        clients[num_clients++] = new_socket;
        printf("Client connected: %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        pthread_t thread_id;
        if (pthread_create(&thread_id, NULL, handle_client, (void *)&new_socket)!= 0) {
            printf("Error creating thread\n");
            close(new_socket);
            num_clients--;
        }
    }

    return 0;
}

void *handle_client(void *arg) {
    int socket = *((int *) arg);
    char message[MAX_LINE];

    while (TRUE) {
        memset(message, 0, MAX_LINE);
        if (recv(socket, message, MAX_LINE-1, 0) <= 0) {
            printf("Client disconnected: %d\n", socket);
            close(socket);
            return NULL;
        }

        message[strcspn(message, "\r\n")] = '\0';
        broadcast_message(socket, message);
    }
}

void broadcast_message(int sender_socket, char *message) {
    int i;
    for (i = 0; i < num_clients; i++) {
        if (clients[i]!= sender_socket) {
            send(clients[i], message, strlen(message), 0);
        }
    }
}

void send_message(int socket, char *message) {
    send(socket, message, strlen(message), 0);
}