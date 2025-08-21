//Falcon-180B DATASET v1.0 Category: Port Scanner ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <pthread.h>

#define MAX 65535
#define TRUE 1
#define FALSE 0
#define THREADS 100

int ports[MAX];
int num_ports = 0;
int thread_id[THREADS];

void *thread_func(void *arg) {
    int port = *(int *) arg;
    char host[20] = "127.0.0.1";
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in serv_addr;
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(port);
    inet_pton(AF_INET, host, &serv_addr.sin_addr);
    if (connect(sock, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) == 0) {
        close(sock);
        ports[port] = 1;
    } else {
        ports[port] = 0;
    }
    return NULL;
}

int main() {
    int i, j, max_fd, client_sock;
    fd_set master_fds, read_fds;
    char buffer[1024];

    for (i = 1; i < MAX; i++) {
        ports[i] = 0;
    }

    FD_ZERO(&master_fds);
    FD_ZERO(&read_fds);

    for (i = 0; i < THREADS; i++) {
        thread_id[i] = i;
        pthread_create(&thread_id[i], NULL, thread_func, (void *) &i);
    }

    for (i = 0; i < THREADS; i++) {
        pthread_join(thread_id[i], NULL);
    }

    for (i = 0; i < MAX; i++) {
        if (ports[i] == 1) {
            printf("Port %d is open.\n", i);
        }
    }

    return 0;
}