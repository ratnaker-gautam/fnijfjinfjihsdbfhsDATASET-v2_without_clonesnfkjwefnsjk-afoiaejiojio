//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <pthread.h>

#define PORT 5000

typedef struct sockaddr_in SA;

struct client {
    int sockfd;
    char name[256];
    char message[256];
    int is_active;
};

struct client clients[10];
int num_clients = 0;

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

void *handle_client(void *arg) {
    struct client *client = (struct client *)arg;
    int sockfd = client->sockfd;
    char name[256];
    char message[256];
    while (1) {
        bzero(name, sizeof(name));
        bzero(message, sizeof(message));
        if (read(sockfd, name, sizeof(name)) <= 0) {
            printf("Client %s disconnected.\n", name);
            client->is_active = 0;
            pthread_mutex_lock(&mutex);
            num_clients--;
            pthread_mutex_unlock(&mutex);
            break;
        }
        if (read(sockfd, message, sizeof(message)) <= 0) {
            printf("Client %s disconnected.\n", name);
            client->is_active = 0;
            pthread_mutex_lock(&mutex);
            num_clients--;
            pthread_mutex_unlock(&mutex);
            break;
        }
        printf("%s: %s\n", name, message);
        int i;
        pthread_mutex_lock(&mutex);
        for (i = 0; i < num_clients; i++) {
            if (clients[i].is_active && strcmp(clients[i].name, name) != 0) {
                send(clients[i].sockfd, name, sizeof(name), 0);
                send(clients[i].sockfd, message, sizeof(message), 0);
            }
        }
        pthread_mutex_unlock(&mutex);
    }
    close(sockfd);
    return NULL;
}

int main() {
    int sockfd, newsockfd, len;
    SA servaddr, cliaddr;
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        printf("Could not create socket.\n");
        return 1;
    }
    bzero(&servaddr, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
    servaddr.sin_port = htons(PORT);
    if (bind(sockfd, (SA *)&servaddr, sizeof(servaddr)) != 0) {
        printf("Could not bind socket.\n");
        return 1;
    }
    if (listen(sockfd, 10) != 0) {
        printf("Could not listen on socket.\n");
        return 1;
    }
    printf("Waiting for connections...\n");
    while (1) {
        len = sizeof(cliaddr);
        newsockfd = accept(sockfd, (SA *)&cliaddr, &len);
        if (newsockfd < 0) {
            printf("Could not accept connection.\n");
            continue;
        }
        pthread_mutex_lock(&mutex);
        if (num_clients < 10) {
            clients[num_clients].sockfd = newsockfd;
            clients[num_clients].is_active = 1;
            num_clients++;
            pthread_t tid;
            pthread_create(&tid, NULL, handle_client, &clients[num_clients - 1]);
        } else {
            send(newsockfd, "Server is full. Please try again later.", 256, 0);
            close(newsockfd);
        }
        pthread_mutex_unlock(&mutex);
    }
    close(sockfd);
    return 0;
}