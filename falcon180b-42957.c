//Falcon-180B DATASET v1.0 Category: Port Scanner ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <pthread.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX_THREADS 100
#define MAX_PORTS 65535

int ports[MAX_PORTS];
int num_ports = 0;
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

void *scan_ports(void *arg) {
    int port = *(int *) arg;
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_port = htons(port);
    inet_pton(AF_INET, "127.0.0.1", &server.sin_addr);

    if (connect(sock, (struct sockaddr *) &server, sizeof(server)) == 0) {
        close(sock);
        pthread_mutex_lock(&mutex);
        ports[num_ports++] = port;
        pthread_mutex_unlock(&mutex);
    } else {
        close(sock);
    }
    return NULL;
}

int main() {
    int i, max_threads = MAX_THREADS;
    pthread_t threads[MAX_THREADS];

    for (i = 1; i <= MAX_PORTS; i++) {
        pthread_create(&threads[i % max_threads], NULL, scan_ports, (void *) &i);
    }

    for (i = 0; i < max_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Open ports:\n");
    for (i = 0; i < num_ports; i++) {
        printf("%d\n", ports[i]);
    }

    return 0;
}