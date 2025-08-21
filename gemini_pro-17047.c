//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <pthread.h>

#define MAX_CLIENTS 100
#define MAX_MESSAGE_LENGTH 1024

int server_socket;
struct sockaddr_in server_address;
int client_sockets[MAX_CLIENTS];

void *handle_client(void *arg) {
    int client_socket = *(int *)arg;
    char message[MAX_MESSAGE_LENGTH];

    while (1) {
        int message_length = recv(client_socket, message, MAX_MESSAGE_LENGTH, 0);

        if (message_length == 0) {
            printf("Client %d disconnected.\n", client_socket);
            close(client_socket);
            pthread_exit(NULL);
        } else if (message_length < 0) {
            perror("recv() failed");
            close(client_socket);
            pthread_exit(NULL);
        }

        printf("Received message from client %d: %s\n", client_socket, message);

        for (int i = 0; i < MAX_CLIENTS; i++) {
            if (client_sockets[i] != -1 && client_sockets[i] != client_socket) {
                send(client_sockets[i], message, message_length, 0);
            }
        }
    }
}

int main() {
    server_socket = socket(AF_INET, SOCK_STREAM, 0);

    if (server_socket == -1) {
        perror("socket() failed");
        return EXIT_FAILURE;
    }

    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(8080);
    server_address.sin_addr.s_addr = INADDR_ANY;

    if (bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) == -1) {
        perror("bind() failed");
        close(server_socket);
        return EXIT_FAILURE;
    }

    if (listen(server_socket, MAX_CLIENTS) == -1) {
        perror("listen() failed");
        close(server_socket);
        return EXIT_FAILURE;
    }

    for (int i = 0; i < MAX_CLIENTS; i++) {
        client_sockets[i] = -1;
    }

    while (1) {
        int client_socket = accept(server_socket, NULL, NULL);

        if (client_socket == -1) {
            perror("accept() failed");
            continue;
        }

        for (int i = 0; i < MAX_CLIENTS; i++) {
            if (client_sockets[i] == -1) {
                client_sockets[i] = client_socket;
                printf("Client %d connected.\n", client_socket);

                pthread_t thread;
                pthread_create(&thread, NULL, handle_client, (void *)&client_socket);

                break;
            }
        }
    }

    close(server_socket);

    return EXIT_SUCCESS;
}