//Falcon-180B DATASET v1.0 Category: Port Scanner ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <pthread.h>

#define MAX_THREADS 100
#define MAX_PORTS 65535

int ports[MAX_PORTS];
int num_threads = 0;
pthread_t threads[MAX_THREADS];
int thread_results[MAX_THREADS];

void *scan_port(void *arg) {
    int port = *(int *) arg;
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_port = htons(port);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(sock, (struct sockaddr *) &server, sizeof(server)) == 0) {
        close(sock);
        thread_results[num_threads++] = port;
    } else {
        close(sock);
    }
    return NULL;
}

int main() {
    for (int i = 1; i <= MAX_PORTS; i++) {
        ports[i-1] = i;
    }

    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_create(&threads[i], NULL, scan_port, (void *) &ports[i*MAX_PORTS/MAX_THREADS]);
    }

    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Open ports:\n");
    for (int i = 0; i < num_threads; i++) {
        printf("%d\n", thread_results[i]);
    }

    return 0;
}