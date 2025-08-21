//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <string.h>
#include <unistd.h>

#define PORT 1234

typedef struct {
    int sock;
    char name[20];
} client_t;

pthread_t romeo_thread, juliet_thread;
client_t romeo, juliet;

void* romeo_func(void* arg) {
    char buf[256];
    while (1) {
        if (recv(romeo.sock, buf, sizeof(buf), 0) > 0) {
            printf("Romeo: %s", buf);
            send(juliet.sock, buf, strlen(buf), 0);
        }
    }
    return NULL;
}

void* juliet_func(void* arg) {
    char buf[256];
    while (1) {
        if (recv(juliet.sock, buf, sizeof(buf), 0) > 0) {
            printf("Juliet: %s", buf);
            send(romeo.sock, buf, strlen(buf), 0);
        }
    }
    return NULL;
}

int main() {
    int server_sock, client_sock;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len;

    if ((server_sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket");
        exit(1);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(server_sock, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind");
        exit(1);
    }

    if (listen(server_sock, 2) < 0) {
        perror("listen");
        exit(1);
    }

    addr_len = sizeof(client_addr);
    if ((client_sock = accept(server_sock, (struct sockaddr*)&client_addr, &addr_len)) < 0) {
        perror("accept");
        exit(1);
    }

    printf("Romeo connected.\n");
    strcpy(romeo.name, "Romeo");
    romeo.sock = client_sock;

    if ((client_sock = accept(server_sock, (struct sockaddr*)&client_addr, &addr_len)) < 0) {
        perror("accept");
        exit(1);
    }

    printf("Juliet connected.\n");
    strcpy(juliet.name, "Juliet");
    juliet.sock = client_sock;

    pthread_create(&romeo_thread, NULL, romeo_func, NULL);
    pthread_create(&juliet_thread, NULL, juliet_func, NULL);

    pthread_join(romeo_thread, NULL);
    pthread_join(juliet_thread, NULL);

    close(client_sock);
    close(server_sock);
    return 0;
}