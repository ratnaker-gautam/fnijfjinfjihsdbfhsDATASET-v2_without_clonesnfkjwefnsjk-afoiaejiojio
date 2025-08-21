//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <sys/time.h>
#include <pthread.h>

#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

int sockfd, newsockfd, portno;
char buffer[BUFFER_SIZE];
int addrlen, client_len;
struct sockaddr_in serv_addr, cli_addr;
int opt = 1;
int num_clients = 0;
pthread_t thread_id[MAX_CLIENTS];

void *handle_client(void *arg) {
    int client_sockfd = *(int *) arg;
    char response[BUFFER_SIZE];
    sprintf(response, "Welcome to the server, client %d!", client_sockfd);
    send(client_sockfd, response, strlen(response), 0);
    close(client_sockfd);
    return NULL;
}

int main(int argc, char *argv[]) {
    char *ip = "127.0.0.1";
    int val;

    if (argc > 1) {
        ip = argv[1];
    }

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("Error creating socket\n");
        exit(1);
    }

    setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = inet_addr(ip);
    serv_addr.sin_port = htons(8080);

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        printf("Error binding to port\n");
        exit(1);
    }

    listen(sockfd, MAX_CLIENTS);

    while (1) {
        addrlen = sizeof(cli_addr);
        newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &addrlen);
        if (newsockfd < 0) {
            printf("Error accepting connection\n");
            exit(1);
        }

        printf("Client connected on port %d\n", ntohs(cli_addr.sin_port));
        num_clients++;

        pthread_create(&thread_id[num_clients - 1], NULL, handle_client, (void *) &newsockfd);
    }

    return 0;
}