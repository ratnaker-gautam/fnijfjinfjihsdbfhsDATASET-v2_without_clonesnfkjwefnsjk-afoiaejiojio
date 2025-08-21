//Falcon-180B DATASET v1.0 Category: Port Scanner ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <sys/time.h>

#define MAX_PORTS 65535
#define THREAD_NUM 10

int port_list[MAX_PORTS];

void *thread_func(void *arg) {
    int thread_id = *(int *) arg;
    int start_port = thread_id * (MAX_PORTS / THREAD_NUM);
    int end_port = (thread_id + 1) * (MAX_PORTS / THREAD_NUM) - 1;

    for (int i = start_port; i <= end_port; i++) {
        if (port_list[i] == 0) {
            port_list[i] = 1;
            printf("Port %d is open.\n", i);
        }
    }

    return NULL;
}

int main() {
    int sock;
    struct sockaddr_in target;
    int opt = 1;
    int thread_id;
    pthread_t threads[THREAD_NUM];

    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket");
        exit(1);
    }

    if (setsockopt(sock, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(1);
    }

    target.sin_family = AF_INET;
    target.sin_port = htons(80);
    inet_pton(AF_INET, "127.0.0.1", &target.sin_addr);

    if (connect(sock, (struct sockaddr *)&target, sizeof(target)) < 0) {
        close(sock);
        return 1;
    }

    for (thread_id = 0; thread_id < THREAD_NUM; thread_id++) {
        pthread_create(&threads[thread_id], NULL, thread_func, &thread_id);
    }

    for (thread_id = 0; thread_id < THREAD_NUM; thread_id++) {
        pthread_join(threads[thread_id], NULL);
    }

    close(sock);

    return 0;
}