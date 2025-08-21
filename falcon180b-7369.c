//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8080
#define BACKLOG 10
#define TRUE 1
#define FALSE 0

int sockfd;
int newsockfd;
int max_clients;
int listenfd;
int opt;
int addrlen;

int client_fds[10];
int max_index = -1;

struct sockaddr_in server_addr;
struct sockaddr_in client_addr[10];

char buffer[1024];

void *thread_fun(void *param) {
    int client_socket = *(int *)param;
    while (TRUE) {
        memset(buffer, 0, sizeof(buffer));
        if (recv(client_socket, buffer, sizeof(buffer), 0) <= 0) {
            close(client_socket);
            return NULL;
        }
        printf("Client %d says: %s\n", client_socket, buffer);
        for (int i = 0; i < max_index; i++) {
            if (client_fds[i]!= client_socket) {
                send(client_fds[i], buffer, strlen(buffer), 0);
            }
        }
    }
}

int main(int argc, char *argv[]) {
    int opt = TRUE;
    setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        printf("Bind failed\n");
        return 1;
    }

    if (listen(sockfd, BACKLOG) < 0) {
        printf("Listen failed\n");
        return 1;
    }

    printf("Server started on port %d\n", PORT);

    while (TRUE) {
        addrlen = sizeof(struct sockaddr_in);
        newsockfd = accept(sockfd, (struct sockaddr *)&client_addr[max_index], &addrlen);

        if (newsockfd < 0) {
            printf("Error on accept\n");
        } else {
            max_index++;
            client_fds[max_index] = newsockfd;
            pthread_t thread_id;
            pthread_create(&thread_id, NULL, thread_fun, (void *)&newsockfd);
        }
    }

    return 0;
}