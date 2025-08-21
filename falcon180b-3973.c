//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <pthread.h>

#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

int sockfd, new_socket[MAX_CLIENTS], addrlen, valread, sd;
struct sockaddr_in serv_addr, cli_addr[MAX_CLIENTS];
char buffer[BUFFER_SIZE];

void *thread(void *ptr);

int main(int argc, char *argv[]) {
    int opt = 1;
    int listener = socket(AF_INET, SOCK_STREAM, 0);

    if (listener == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    setsockopt(listener, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(8000);

    if (bind(listener, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(listener, 3) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    addrlen = sizeof(cli_addr[0]);
    puts("Waiting for connections...");

    while (1) {
        sd = accept(listener, (struct sockaddr *)&cli_addr[0], &addrlen);

        if (sd < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        puts("New connection");

        pthread_t thread_id;
        pthread_create(&thread_id, NULL, thread, (void *)&sd);
    }

    return 0;
}

void *thread(void *ptr) {
    int sockfd = *((int *) ptr);
    char buffer[BUFFER_SIZE];

    while (1) {
        bzero(buffer, BUFFER_SIZE);
        valread = read(sockfd, buffer, BUFFER_SIZE);

        if (valread <= 0) {
            if (valread == 0)
                printf("Connection closed by client\n");
            else
                perror("read");

            close(sockfd);
            pthread_exit(0);
        }

        printf("Received string: %s\n", buffer);

        send(sockfd, buffer, strlen(buffer), 0);
    }
}