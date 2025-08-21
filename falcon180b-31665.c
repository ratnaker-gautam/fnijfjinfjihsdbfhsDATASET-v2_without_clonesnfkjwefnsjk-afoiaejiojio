//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <pthread.h>

#define TRUE 1
#define FALSE 0
#define PORT 8080
#define BACKLOG 10
#define MAX_REQUEST_SIZE 1024
#define THREADS_COUNT 10

typedef struct {
    int sock;
    char ip[16];
} client_t;

void *handle_request(void *arg);

int main(int argc, char **argv) {
    int server_sock, new_sock, addrlen, client_sock;
    struct sockaddr_in server_addr, client_addr;
    char buffer[MAX_REQUEST_SIZE];
    pthread_t threads[THREADS_COUNT];

    if ((server_sock = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(server_sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    if (listen(server_sock, BACKLOG) == -1) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    addrlen = sizeof(client_addr);

    while (TRUE) {
        if ((new_sock = accept(server_sock, (struct sockaddr *)&client_addr, (socklen_t*)&addrlen)) == -1) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        strcpy(buffer, "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\nConnection: close\r\n\r\n");
        strcat(buffer, "<html><head><title>Welcome</title></head><body><h1>Hello, client!</h1></body></html>");

        send(new_sock, buffer, strlen(buffer), 0);
        close(new_sock);
    }

    return 0;
}

void *handle_request(void *arg) {
    client_t *client = (client_t*)arg;
    char buffer[MAX_REQUEST_SIZE];
    int bytes_received;

    while (TRUE) {
        bytes_received = recv(client->sock, buffer, MAX_REQUEST_SIZE, 0);

        if (bytes_received <= 0) {
            break;
        }

        printf("Client %s sent: %s", client->ip, buffer);
    }

    close(client->sock);
    free(client);
}