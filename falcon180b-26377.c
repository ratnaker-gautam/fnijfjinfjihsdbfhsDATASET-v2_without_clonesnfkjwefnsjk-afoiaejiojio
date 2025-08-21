//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <pthread.h>

#define PORT "8080"
#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

int sockfd, new_socket, addrlen;
struct sockaddr_in serv_addr, cli_addr;
char buffer[BUFFER_SIZE];
char *message;
pthread_t thread_id;

void *thread_function(void *arg) {
    int client_socket = *((int *) arg);
    while (1) {
        bzero(buffer, BUFFER_SIZE);
        recv(client_socket, buffer, BUFFER_SIZE, 0);
        printf("Client %d sent message: %s\n", client_socket, buffer);
        send(client_socket, "Message received", strlen("Message received"), 0);
    }
}

int main() {
    int opt = 1, activity, max_sd, client_socket[MAX_CLIENTS], sd;
    char hostname[20];
    struct hostent *server;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        fprintf(stderr, "ERROR opening socket");
        exit(1);
    }

    setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(atoi(PORT));

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        fprintf(stderr, "ERROR on binding");
        exit(1);
    }

    listen(sockfd, MAX_CLIENTS);

    printf("Waiting for connections...\n");

    addrlen = sizeof(cli_addr);
    while (1) {
        bzero(buffer, BUFFER_SIZE);
        new_socket = accept(sockfd, (struct sockaddr *) &cli_addr, (socklen_t *) &addrlen);
        if (new_socket < 0) {
            fprintf(stderr, "ERROR on accept");
            exit(1);
        }

        printf("New connection! Socket fd is %d\n", new_socket);

        for (sd = 0; sd < MAX_CLIENTS; sd++) {
            if (client_socket[sd] == 0) {
                client_socket[sd] = new_socket;
                break;
            }
        }

        if (sd == MAX_CLIENTS) {
            send(new_socket, "Server is full. Please try again later.", strlen("Server is full. Please try again later."), 0);
            close(new_socket);
        } else {
            pthread_create(&thread_id, NULL, thread_function, (void *) &new_socket);
        }
    }

    return 0;
}