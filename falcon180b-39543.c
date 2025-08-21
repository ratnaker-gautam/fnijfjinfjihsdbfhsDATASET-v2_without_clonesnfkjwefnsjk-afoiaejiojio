//Falcon-180B DATASET v1.0 Category: File Synchronizer ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <pthread.h>

#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

int clients[MAX_CLIENTS];
int num_clients = 0;

void *listen_thread(void *arg) {
    int server_socket = *(int *) arg;

    while (1) {
        int client_socket = accept(server_socket, NULL, NULL);
        if (client_socket == -1) {
            perror("accept");
            exit(1);
        }

        printf("Client connected: %d\n", client_socket);

        for (int i = 0; i < num_clients; i++) {
            if (clients[i] == -1) {
                clients[i] = client_socket;
                num_clients++;
                break;
            }
        }

        if (num_clients == MAX_CLIENTS) {
            close(client_socket);
            printf("Server is full.\n");
        }
    }
}

void *receive_thread(void *arg) {
    int client_socket = *(int *) arg;
    char buffer[BUFFER_SIZE];

    while (1) {
        memset(buffer, 0, BUFFER_SIZE);
        int bytes_received = recv(client_socket, buffer, BUFFER_SIZE, 0);

        if (bytes_received == 0) {
            printf("Client disconnected: %d\n", client_socket);
            close(client_socket);

            for (int i = 0; i < num_clients; i++) {
                if (clients[i] == client_socket) {
                    clients[i] = -1;
                    num_clients--;
                    break;
                }
            }

            pthread_exit(NULL);
        }

        printf("Received message from client %d: %s\n", client_socket, buffer);

        for (int i = 0; i < num_clients; i++) {
            if (clients[i]!= client_socket) {
                send(clients[i], buffer, strlen(buffer), 0);
            }
        }
    }
}

int main() {
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("socket");
        exit(1);
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(server_socket, (struct sockaddr *) &server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        exit(1);
    }

    if (listen(server_socket, 10) == -1) {
        perror("listen");
        exit(1);
    }

    printf("Server is listening on port 8080.\n");

    pthread_t listen_thread_id;
    pthread_t receive_thread_id;

    pthread_create(&listen_thread_id, NULL, listen_thread, (void *) &server_socket);
    pthread_join(listen_thread_id, NULL);

    pthread_create(&receive_thread_id, NULL, receive_thread, (void *) &server_socket);
    pthread_join(receive_thread_id, NULL);

    close(server_socket);
    return 0;
}