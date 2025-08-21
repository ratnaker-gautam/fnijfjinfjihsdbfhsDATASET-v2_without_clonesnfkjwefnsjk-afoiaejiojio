//Falcon-180B DATASET v1.0 Category: Port Scanner ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX_PORTS 65535
#define THREADS_NUM 10

void *scan_ports(void *arg) {
    int thread_num = *(int *) arg;
    int start_port = 1;
    int end_port = MAX_PORTS;
    int i;

    if (thread_num > 0) {
        start_port = thread_num * (MAX_PORTS / THREADS_NUM) + 1;
        end_port = (thread_num + 1) * (MAX_PORTS / THREADS_NUM) - 1;
    }

    for (i = start_port; i <= end_port; i++) {
        int sock = socket(AF_INET, SOCK_STREAM, 0);
        struct sockaddr_in server;
        server.sin_family = AF_INET;
        server.sin_port = htons(i);
        server.sin_addr.s_addr = inet_addr("127.0.0.1");

        if (connect(sock, (struct sockaddr *)&server, sizeof(server)) == 0) {
            printf("Thread %d: Port %d is open\n", thread_num, i);
            close(sock);
        } else {
            printf("Thread %d: Port %d is closed\n", thread_num, i);
        }
    }

    return NULL;
}

int main() {
    pthread_t threads[THREADS_NUM];
    int i;

    for (i = 0; i < THREADS_NUM; i++) {
        pthread_create(&threads[i], NULL, scan_ports, (void *)&i);
    }

    for (i = 0; i < THREADS_NUM; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}