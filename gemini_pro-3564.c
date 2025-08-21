//GEMINI-pro DATASET v1.0 Category: Medical Store Management System ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <semaphore.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <errno.h>

#define MAX_CLIENTS 10
#define SEM_NAME "/mysem"

typedef struct {
    int sockfd;
    pthread_t tid;
    char name[256];
} client_t;

client_t clients[MAX_CLIENTS];
sem_t sem;

void *client_thread(void *arg) {
    client_t *client = (client_t *)arg;
    char buf[1024];
    int n;

    while ((n = read(client->sockfd, buf, sizeof(buf))) > 0) {
        buf[n] = '\0';
        printf("Client %s: %s\n", client->name, buf);

        if (strcmp(buf, "EXIT") == 0) {
            break;
        }

        write(client->sockfd, "OK", 2);
    }

    close(client->sockfd);
    pthread_exit(NULL);

    return NULL;
}

int main(int argc, char **argv) {
    int listenfd, connfd;
    struct sockaddr_in servaddr;
    int i;

    sem_init(&sem, 0, 0);

    listenfd = socket(AF_INET, SOCK_STREAM, 0);
    if (listenfd == -1) {
        perror("socket");
        exit(1);
    }

    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(5000);
    servaddr.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(listenfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
        perror("bind");
        exit(1);
    }

    if (listen(listenfd, MAX_CLIENTS) == -1) {
        perror("listen");
        exit(1);
    }

    for (i = 0; i < MAX_CLIENTS; i++) {
        clients[i].sockfd = -1;
    }

    while (1) {
        connfd = accept(listenfd, NULL, NULL);
        if (connfd == -1) {
            perror("accept");
            continue;
        }

        for (i = 0; i < MAX_CLIENTS; i++) {
            if (clients[i].sockfd == -1) {
                clients[i].sockfd = connfd;
                pthread_create(&clients[i].tid, NULL, client_thread, &clients[i]);
                break;
            }
        }

        if (i == MAX_CLIENTS) {
            close(connfd);
        }
    }

    close(listenfd);
    sem_destroy(&sem);

    return 0;
}