//Falcon-180B DATASET v1.0 Category: Port Scanner ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <stdbool.h>

#define MAX_THREADS 100
#define BUFFER_SIZE 1024

typedef struct {
    int sock;
    struct sockaddr_in addr;
} thread_data_t;

void *scan_port(void *arg) {
    thread_data_t *data = (thread_data_t *) arg;
    char buffer[BUFFER_SIZE] = {0};
    int bytes_received = 0;

    if (connect(data->sock, (struct sockaddr *) &data->addr, sizeof(data->addr)) == -1) {
        printf("Port %d is closed\n", ntohs(data->addr.sin_port));
        close(data->sock);
        return NULL;
    }

    printf("Port %d is open\n", ntohs(data->addr.sin_port));
    close(data->sock);

    return NULL;
}

int main() {
    int port_start = 1;
    int port_end = 1024;
    int max_threads = MAX_THREADS;
    int num_threads = 0;
    pthread_t threads[MAX_THREADS];
    struct sockaddr_in server_addr;

    if (port_start > port_end) {
        printf("Invalid port range\n");
        return -1;
    }

    if (geteuid()!= 0) {
        printf("This program must be run as root\n");
        return -1;
    }

    if ((server_addr.sin_family = AF_INET) == -1) {
        printf("Error setting address family\n");
        return -1;
    }

    if ((server_addr.sin_port = htons(port_start)) == -1) {
        printf("Error setting port number\n");
        return -1;
    }

    if ((server_addr.sin_addr.s_addr = INADDR_ANY) == -1) {
        printf("Error setting IP address\n");
        return -1;
    }

    for (int i = port_start; i <= port_end && num_threads < max_threads; i++) {
        if (pthread_create(&threads[num_threads], NULL, scan_port, (void *) &server_addr)!= 0) {
            printf("Error creating thread: %s\n", strerror(errno));
            return -1;
        }
        num_threads++;
        server_addr.sin_port = htons(i);
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}