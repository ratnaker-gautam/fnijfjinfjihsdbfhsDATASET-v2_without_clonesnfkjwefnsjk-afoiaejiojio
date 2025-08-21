//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define MAX_MSG_SIZE 1024

int sockfd;
int client_socks[MAX_CLIENTS];
int num_clients = 0;

void *handle_client(void *arg);

int main() {
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        printf("Failed to create socket!\n");
        exit(1);
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Failed to bind socket!\n");
        exit(1);
    }

    if (listen(sockfd, MAX_CLIENTS) == -1) {
        printf("Failed to listen on socket!\n");
        exit(1);
    }

    printf("Server listening on port %d...\n", PORT);

    while (1) {
        int client_sock = accept(sockfd, NULL, NULL);
        if (client_sock == -1) {
            printf("Failed to accept client connection!\n");
            continue;
        }

        for (int i = 0; i < MAX_CLIENTS; i++) {
            if (client_socks[i] == -1) {
                client_socks[i] = client_sock;
                num_clients++;
                printf("Client %d connected.\n", num_clients);
                break;
            }
        }

        if (num_clients >= MAX_CLIENTS) {
            send(client_sock, "Server is full.\n", strlen("Server is full.\n"), 0);
            close(client_sock);
            continue;
        }

        pthread_t thread_id;
        pthread_create(&thread_id, NULL, handle_client, (void *)client_sock);
    }

    return 0;
}

void *handle_client(void *arg) {
    int client_sock = *(int *)arg;

    char buffer[MAX_MSG_SIZE];
    while (1) {
        memset(buffer, 0, MAX_MSG_SIZE);
        int bytes_received = recv(client_sock, buffer, MAX_MSG_SIZE, 0);
        if (bytes_received <= 0) {
            close(client_sock);
            pthread_exit(NULL);
        }

        printf("Client %d sent: %s\n", client_sock, buffer);

        for (int i = 0; i < MAX_CLIENTS; i++) {
            if (client_socks[i]!= -1 && client_socks[i]!= client_sock) {
                send(client_socks[i], buffer, strlen(buffer), 0);
            }
        }
    }
}