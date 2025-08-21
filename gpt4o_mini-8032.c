//GPT-4o-mini DATASET v1.0 Category: Port Scanner ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <unistd.h>
#include <sys/socket.h>
#include <pthread.h>

#define MAX_THREADS 100
#define PORT_RANGE 65536
#define TIMEOUT 1

typedef struct {
    char *ip_address;
    int start_port;
    int end_port;
} scanner_args;

void *scan_port(void *args) {
    scanner_args *data = (scanner_args *)args;
    char *ip = data->ip_address;
    int start = data->start_port;
    int end = data->end_port;

    for (int port = start; port <= end; port++) {
        int sock;
        struct sockaddr_in target;

        sock = socket(AF_INET, SOCK_STREAM, 0);
        if (sock < 0) {
            perror("Socket creation failed");
            return NULL;
        }

        target.sin_family = AF_INET;
        target.sin_port = htons(port);
        target.sin_addr.s_addr = inet_addr(ip);

        // Set socket timeout
        struct timeval timeout;
        timeout.tv_sec = TIMEOUT;
        timeout.tv_usec = 0;
        setsockopt(sock, SOL_SOCKET, SO_SNDTIMEO, &timeout, sizeof(timeout));

        // Attempt to connect
        if (connect(sock, (struct sockaddr *)&target, sizeof(target)) == 0) {
            printf("Port %d is open on %s\n", port, ip);
        }

        close(sock);
    }
    return NULL;
}

int main(int argc, char *argv[]) {
    if (argc != 4) {
        printf("Usage: %s <ip_address> <start_port> <end_port>\n", argv[0]);
        return 1;
    }

    char *ip_address = argv[1];
    int start_port = atoi(argv[2]);
    int end_port = atoi(argv[3]);

    if (start_port < 1 || end_port > PORT_RANGE || start_port > end_port) {
        printf("Invalid port range. Ensure 1 <= start_port <= end_port <= 65535.\n");
        return 1;
    }

    pthread_t threads[MAX_THREADS];
    int thread_count = 0;

    for (int i = start_port; i <= end_port; i += 100) { // Divide range into chunks
        scanner_args *args = malloc(sizeof(scanner_args));
        args->ip_address = ip_address;
        args->start_port = i;
        args->end_port = (i + 99 <= end_port) ? (i + 99) : end_port;

        if (pthread_create(&threads[thread_count], NULL, scan_port, (void *)args) != 0) {
            perror("Failed to create thread");
            return 1;
        }

        thread_count++;
    }

    // Wait for all threads to finish
    for (int i = 0; i < thread_count; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Port scanning completed for %s from %d to %d.\n", ip_address, start_port, end_port);
    return 0;
}