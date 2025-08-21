//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <pthread.h>

#define MAX_CLIENTS 10
#define MAX_MSG_LEN 1024

typedef struct client_info {
    int sockfd;
    char username[256];
    pthread_t thread_id;
} client_info;

pthread_mutex_t mutex_msg;
client_info clients[MAX_CLIENTS];

void *client_handler(void *arg) {
    client_info *client = (client_info *)arg;
    char msg[MAX_MSG_LEN + 1] = {0};
    int n = 0;
    while ((n = recv(client->sockfd, msg, MAX_MSG_LEN, 0)) > 0) {
        msg[n] = '\0';
        if (strncmp(msg, "/exit", 5) == 0) {
            pthread_mutex_lock(&mutex_msg);
            printf("Client %s (%d) has left the chat.\n", client->username, client->sockfd);
            for (int i = 0; i < MAX_CLIENTS; i++) {
                if (clients[i].sockfd == client->sockfd) {
                    clients[i].sockfd = -1;
                    clients[i].username[0] = '\0';
                    pthread_mutex_unlock(&mutex_msg);
                    pthread_cancel(client->thread_id);
                    free(client);
                    return NULL;
                }
            }
        } else {
            pthread_mutex_lock(&mutex_msg);
            printf("Client %s (%d): %s\n", client->username, client->sockfd, msg);
            for (int i = 0; i < MAX_CLIENTS; i++) {
                if (clients[i].sockfd != -1) {
                    send(clients[i].sockfd, msg, strlen(msg), 0);
                }
            }
            pthread_mutex_unlock(&mutex_msg);
        }
    }
    if (n == 0) {
        pthread_mutex_lock(&mutex_msg);
        printf("Client %s (%d) has disconnected.\n", client->username, client->sockfd);
        for (int i = 0; i < MAX_CLIENTS; i++) {
            if (clients[i].sockfd == client->sockfd) {
                clients[i].sockfd = -1;
                clients[i].username[0] = '\0';
                pthread_mutex_unlock(&mutex_msg);
                pthread_cancel(client->thread_id);
                free(client);
                return NULL;
            }
        }
    }
    pthread_mutex_unlock(&mutex_msg);
    free(client);
    return NULL;
}

int main() {
    pthread_mutex_init(&mutex_msg, NULL);
    int server_sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sockfd == -1) {
        perror("socket");
        return -1;
    }
    int optval = 1;
    if (setsockopt(server_sockfd, SOL_SOCKET, SO_REUSEADDR, &optval, sizeof(optval)) == -1) {
        perror("setsockopt");
        return -1;
    }
    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_addr.s_addr = INADDR_ANY,
        .sin_port = htons(8080),
    };
    if (bind(server_sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        return -1;
    }
    if (listen(server_sockfd, MAX_CLIENTS) == -1) {
        perror("listen");
        return -1;
    }
    printf("Server is listening on port 8080.\n");
    int client_sockfd = 0;
    int num_clients = 0;
    while (1) {
        client_sockfd = accept(server_sockfd, NULL, NULL);
        if (client_sockfd == -1) {
            perror("accept");
            continue;
        }
        if (num_clients >= MAX_CLIENTS) {
            send(client_sockfd, "Server is full. Please try again later.\n", strlen("Server is full. Please try again later.\n"), 0);
            close(client_sockfd);
            continue;
        }
        char username[256] = {0};
        recv(client_sockfd, username, sizeof(username), 0);
        pthread_mutex_lock(&mutex_msg);
        printf("Client %s (%d) has joined the chat.\n", username, client_sockfd);
        for (int i = 0; i < MAX_CLIENTS; i++) {
            if (clients[i].sockfd == -1) {
                clients[i].sockfd = client_sockfd;
                strcpy(clients[i].username, username);
                pthread_create(&clients[i].thread_id, NULL, client_handler, &clients[i]);
                num_clients++;
                break;
            }
        }
        pthread_mutex_unlock(&mutex_msg);
    }
    pthread_mutex_destroy(&mutex_msg);
    close(server_sockfd);
    return 0;
}