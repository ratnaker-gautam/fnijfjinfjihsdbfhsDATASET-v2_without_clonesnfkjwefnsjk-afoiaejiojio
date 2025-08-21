//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

int sockfd, newsockfd, client_socket[MAX_CLIENTS];
int opt = 1;
int addrlen;
struct sockaddr_in server_addr, client_addr[MAX_CLIENTS];
char buffer[BUFFER_SIZE];

void *handle_client(void *arg) {
    int client_sock = *(int *) arg;
    while (1) {
        memset(buffer, 0, BUFFER_SIZE);
        int bytes_recv = recv(client_sock, buffer, BUFFER_SIZE, 0);
        if (bytes_recv <= 0) {
            break;
        }
        send(client_sock, buffer, strlen(buffer), 0);
    }
    close(client_sock);
    pthread_exit(NULL);
}

int main() {
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("Error creating socket\n");
        return 1;
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        printf("Error binding socket\n");
        return 1;
    }

    if (listen(sockfd, MAX_CLIENTS) < 0) {
        printf("Error listening on socket\n");
        return 1;
    }

    printf("Server started on port %d\n", PORT);

    while (1) {
        addrlen = sizeof(client_addr[0]);
        newsockfd = accept(sockfd, (struct sockaddr *)&client_addr[0], &addrlen);
        if (newsockfd < 0) {
            printf("Error accepting connection\n");
            continue;
        }

        pthread_t thread_id;
        pthread_create(&thread_id, NULL, handle_client, (void *)&newsockfd);
    }

    return 0;
}