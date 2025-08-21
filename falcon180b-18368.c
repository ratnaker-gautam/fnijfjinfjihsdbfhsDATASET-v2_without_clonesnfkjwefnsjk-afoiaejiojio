//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <pthread.h>

#define MAX_CLIENTS 10
#define PORT 5000
#define BACKLOG 10

int sockfd, newsockfd, clilen;
struct sockaddr_in serv_addr, cli_addr;
int opt = 1;
char buffer[1024];

pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

void *handle_client(void *arg) {
    int client_socket = *(int *) arg;
    char *message = "Welcome to the Smart Home Automation System!\n";
    send(client_socket, message, strlen(message), 0);
    close(client_socket);
}

int main() {
    int i, maxi, newsockfd, valread, sd, master_socket = socket(AF_INET, SOCK_STREAM, 0);

    if (master_socket == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    setsockopt(master_socket, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(master_socket, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(master_socket, BACKLOG) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    printf("Waiting for connections...\n");

    while (1) {
        clilen = sizeof(cli_addr);
        newsockfd = accept(master_socket, (struct sockaddr *) &cli_addr, &clilen);

        if (newsockfd < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        pthread_t thread_id;
        pthread_create(&thread_id, NULL, handle_client, (void *) &newsockfd);
    }

    return 0;
}