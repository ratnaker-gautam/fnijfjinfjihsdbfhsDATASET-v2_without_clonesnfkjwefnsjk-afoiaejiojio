//Falcon-180B DATASET v1.0 Category: Port Scanner ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/time.h>

#define MAX_PORT_NUM 65535
#define MAX_THREADS 100
#define BUF_SIZE 1024

void *scan_port(void *arg) {
    int sock = *(int *) arg;
    struct sockaddr_in server;
    int addrlen = sizeof(server);

    char buffer[BUF_SIZE];
    int bytes_received;

    for (int i = 1; i <= MAX_PORT_NUM; i++) {
        server.sin_family = AF_INET;
        server.sin_port = htons(i);
        server.sin_addr.s_addr = INADDR_ANY;

        if (connect(sock, (struct sockaddr *) &server, addrlen) == 0) {
            printf("Port %d is open\n", i);
        } else {
            printf("Port %d is closed\n", i);
        }

        close(sock);
    }

    return NULL;
}

int main() {
    int max_threads = MAX_THREADS;
    pthread_t threads[max_threads];
    int socks[max_threads];

    for (int i = 0; i < max_threads; i++) {
        socks[i] = socket(AF_INET, SOCK_STREAM, 0);
        if (socks[i] == -1) {
            printf("Error creating socket\n");
            exit(1);
        }
    }

    for (int i = 0; i < max_threads; i++) {
        pthread_create(&threads[i], NULL, scan_port, &socks[i]);
    }

    for (int i = 0; i < max_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}