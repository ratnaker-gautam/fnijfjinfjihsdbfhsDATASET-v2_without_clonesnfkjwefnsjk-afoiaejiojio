//Falcon-180B DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <pthread.h>

#define BUF_SIZE 1024
#define THREAD_NUM 3

int sock;

void *thread_func(void *param) {
    char buf[BUF_SIZE];
    int n = 0;

    while (1) {
        memset(buf, 0, BUF_SIZE);
        n = recv(sock, buf, BUF_SIZE, 0);
        if (n <= 0) {
            break;
        }
        printf("Thread %d received: %s\n", *(int *)param, buf);
    }

    return NULL;
}

int main() {
    struct sockaddr_in server_addr;
    int threads[THREAD_NUM];
    pthread_t tid[THREAD_NUM];

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(12345);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("connect");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < THREAD_NUM; i++) {
        threads[i] = i + 1;
        pthread_create(&tid[i], NULL, thread_func, (void *)&threads[i]);
    }

    for (int i = 0; i < THREAD_NUM; i++) {
        pthread_join(tid[i], NULL);
    }

    close(sock);

    return 0;
}