//Falcon-180B DATASET v1.0 Category: Port Scanner ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <pthread.h>

#define MAX_THREADS 10
#define MAX_PORTS 65535

struct port_info {
    int port;
    char status;
};

void *scan_ports(void *arg) {
    int thread_id = *(int *) arg;
    int start_port = thread_id * (MAX_PORTS / MAX_THREADS) + 1;
    int end_port = (thread_id == MAX_THREADS - 1)? MAX_PORTS : start_port + (MAX_PORTS / MAX_THREADS) - 1;

    for (int port = start_port; port <= end_port; port++) {
        struct sockaddr_in server_addr;
        int sock = socket(AF_INET, SOCK_STREAM, 0);

        if (sock == -1) {
            printf("Thread %d: Error creating socket\n", thread_id);
            continue;
        }

        server_addr.sin_family = AF_INET;
        server_addr.sin_port = htons(port);
        server_addr.sin_addr.s_addr = INADDR_ANY;

        if (connect(sock, (struct sockaddr *) &server_addr, sizeof(server_addr)) == -1) {
            printf("Thread %d: Port %d is closed\n", thread_id, port);
        } else {
            printf("Thread %d: Port %d is open\n", thread_id, port);
        }

        close(sock);
    }

    return NULL;
}

int main() {
    pthread_t threads[MAX_THREADS];

    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_create(&threads[i], NULL, scan_ports, (void *) &i);
    }

    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}