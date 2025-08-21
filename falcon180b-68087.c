//Falcon-180B DATASET v1.0 Category: Port Scanner ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <pthread.h>

#define MAX_THREADS 100
#define MAX_PORTS 65535

struct port_info {
    int port;
    char *ip;
    int is_open;
};

void *scan_ports(void *arg) {
    int thread_id = *(int *) arg;
    int start_port = thread_id * MAX_PORTS / MAX_THREADS;
    int end_port = (thread_id + 1) * MAX_PORTS / MAX_THREADS - 1;

    for (int port = start_port; port <= end_port; port++) {
        struct sockaddr_in server_addr;
        int sockfd = socket(AF_INET, SOCK_STREAM, 0);

        memset(&server_addr, 0, sizeof(server_addr));
        server_addr.sin_family = AF_INET;
        server_addr.sin_port = htons(port);
        inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

        if (connect(sockfd, (struct sockaddr *) &server_addr, sizeof(server_addr)) == 0) {
            close(sockfd);
            printf("Thread %d: Port %d is open\n", thread_id, port);
        } else {
            printf("Thread %d: Port %d is closed\n", thread_id, port);
        }
    }

    return NULL;
}

int main() {
    pthread_t threads[MAX_THREADS];
    int thread_ids[MAX_THREADS];

    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_create(&threads[i], NULL, scan_ports, &i);
        thread_ids[i] = i;
    }

    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}