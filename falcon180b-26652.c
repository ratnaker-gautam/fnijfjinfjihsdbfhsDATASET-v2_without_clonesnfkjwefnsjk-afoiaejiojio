//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: mathematical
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

typedef struct {
    int sockfd;
    struct sockaddr_in addr;
} thread_data_t;

void *thread_func(void *arg) {
    thread_data_t *thread_data = (thread_data_t *) arg;
    char buffer[1024];

    while (TRUE) {
        memset(buffer, 0, sizeof(buffer));
        int bytes_received = recv(thread_data->sockfd, buffer, sizeof(buffer), 0);

        if (bytes_received <= 0) {
            break;
        }

        printf("Thread %d received message: %s\n", pthread_self(), buffer);
    }

    return NULL;
}

int main() {
    int listen_sockfd, client_sockfd, opt = TRUE;
    socklen_t addrlen;
    struct sockaddr_in server_addr, client_addr;

    listen_sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (listen_sockfd == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    setsockopt(listen_sockfd, SOL_SOCKET, SO_REUSEADDR, (char *)&opt, sizeof(opt));

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(listen_sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    if (listen(listen_sockfd, BACKLOG) == -1) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    while (TRUE) {
        addrlen = sizeof(client_addr);
        client_sockfd = accept(listen_sockfd, (struct sockaddr *)&client_addr, &addrlen);

        if (client_sockfd == -1) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        printf("Client %s:%d connected\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        pthread_t thread_id;
        pthread_create(&thread_id, NULL, thread_func, (void *)&client_addr);
    }

    return 0;
}