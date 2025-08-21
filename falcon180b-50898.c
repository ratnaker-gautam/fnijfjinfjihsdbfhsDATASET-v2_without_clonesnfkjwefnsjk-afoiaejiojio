//Falcon-180B DATASET v1.0 Category: Firewall ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <pthread.h>

#define BUF_SIZE 1024
#define THREAD_NUM 10

int g_listen_sock = -1;
int g_thread_id[THREAD_NUM] = {0};
pthread_t g_thread_handle[THREAD_NUM] = {0};

void *thread_func(void *arg) {
    int sock = *(int *)arg;
    char buf[BUF_SIZE] = {0};

    while (1) {
        memset(buf, 0, BUF_SIZE);
        int ret = recv(sock, buf, BUF_SIZE - 1, 0);
        if (ret <= 0) {
            break;
        }

        char *p = strstr(buf, "attack");
        if (p!= NULL) {
            close(sock);
            return NULL;
        }
    }

    close(sock);
    return NULL;
}

int main() {
    int listen_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_sock == -1) {
        printf("socket error\n");
        return -1;
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(listen_sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("bind error\n");
        return -1;
    }

    if (listen(listen_sock, 5) == -1) {
        printf("listen error\n");
        return -1;
    }

    g_listen_sock = listen_sock;

    for (int i = 0; i < THREAD_NUM; i++) {
        g_thread_id[i] = i;
        pthread_create(&g_thread_handle[i], NULL, thread_func, (void *)&g_listen_sock);
    }

    while (1) {
        sleep(1000);
    }

    return 0;
}