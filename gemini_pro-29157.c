//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8080
#define MAX_CONNECTIONS 10

typedef struct client_info {
    int sockfd;
    struct sockaddr_in addr;
    char name[100];
} client_info;

int server_sockfd;
client_info clients[MAX_CONNECTIONS];
int num_clients = 0;

void *handle_client(void *arg) {
    int i;
    client_info *client = (client_info *)arg;
    char buffer[1024];
    while (1) {
        memset(buffer, 0, sizeof(buffer));
        if (recv(client->sockfd, buffer, sizeof(buffer), 0) == -1) {
            perror("recv");
            pthread_exit(NULL);
        }
        if (strcmp(buffer, "exit") == 0) {
            printf("Client %s disconnected.\n", client->name);
            close(client->sockfd);
            for (i = 0; i < num_clients; i++) {
                if (clients[i].sockfd == client->sockfd) {
                    clients[i] = clients[num_clients - 1];
                    num_clients--;
                    break;
                }
            }
            pthread_exit(NULL);
        } else {
            printf("Received message from %s: %s\n", client->name, buffer);
            for (i = 0; i < num_clients; i++) {
                if (clients[i].sockfd != client->sockfd) {
                    if (send(clients[i].sockfd, buffer, strlen(buffer), 0) == -1) {
                        perror("send");
                        pthread_exit(NULL);
                    }
                }
            }
        }
    }
}

int main() {
    int i;
    struct sockaddr_in server_addr;
    pthread_t threads[MAX_CONNECTIONS];
    server_sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sockfd == -1) {
        perror("socket");
        return -1;
    }
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);
    if (bind(server_sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        return -1;
    }
    if (listen(server_sockfd, MAX_CONNECTIONS) == -1) {
        perror("listen");
        return -1;
    }
    while (1) {
        client_info client;
        socklen_t len = sizeof(client.addr);
        client.sockfd = accept(server_sockfd, (struct sockaddr *)&client.addr, &len);
        if (client.sockfd == -1) {
            perror("accept");
            continue;
        }
        printf("New client connected from %s:%d\n", inet_ntoa(client.addr.sin_addr), ntohs(client.addr.sin_port));
        if (num_clients >= MAX_CONNECTIONS) {
            printf("Server is full. Please try again later.\n");
            close(client.sockfd);
            continue;
        }
        recv(client.sockfd, client.name, sizeof(client.name), 0);
        printf("Client name: %s\n", client.name);
        clients[num_clients] = client;
        num_clients++;
        pthread_create(&threads[num_clients - 1], NULL, handle_client, (void *)&clients[num_clients - 1]);
    }
    return 0;
}