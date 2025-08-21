//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: scalable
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
#include <time.h>
#include <pthread.h>

#define SERVER_PORT 8080
#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

int server_socket;
int client_sockets[MAX_CLIENTS];
int client_count = 0;

void *handle_client(void *arg);

int main() {
    int opt = 1;
    int result;
    struct sockaddr_in server_addr;
    struct sockaddr_in client_addr;
    socklen_t addrlen = sizeof(client_addr);

    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket");
        exit(1);
    }

    if (setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(SERVER_PORT);

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind");
        exit(1);
    }

    if (listen(server_socket, MAX_CLIENTS) < 0) {
        perror("listen");
        exit(1);
    }

    printf("Server started on port %d\n", SERVER_PORT);

    while (1) {
        printf("Waiting for client...\n");
        addrlen = sizeof(client_addr);
        if ((client_sockets[client_count] = accept(server_socket, (struct sockaddr *)&client_addr, &addrlen)) < 0) {
            perror("accept");
            exit(1);
        }

        printf("Client connected\n");
        pthread_t thread_id;
        pthread_create(&thread_id, NULL, handle_client, (void *)&client_sockets[client_count]);
        client_count++;
    }

    return 0;
}

void *handle_client(void *arg) {
    int client_socket = *((int *) arg);
    char buffer[BUFFER_SIZE];

    while (1) {
        memset(buffer, 0, BUFFER_SIZE);
        int result = recv(client_socket, buffer, BUFFER_SIZE, 0);
        if (result <= 0) {
            printf("Client disconnected\n");
            close(client_socket);
            pthread_exit(0);
        }

        printf("Received message: %s\n", buffer);

        struct timeval tv;
        gettimeofday(&tv, NULL);
        time_t seconds = tv.tv_sec;
        int microseconds = tv.tv_usec;
        char timestamp[100];
        strftime(timestamp, 100, "%Y-%m-%d %H:%M:%S", localtime(&seconds));
        sprintf(buffer, "Server: %s.%06d - Message received\n", timestamp, microseconds);

        send(client_socket, buffer, strlen(buffer), 0);
    }

    return 0;
}