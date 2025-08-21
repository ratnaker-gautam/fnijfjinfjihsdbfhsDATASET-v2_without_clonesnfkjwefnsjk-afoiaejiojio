//GPT-4o-mini DATASET v1.0 Category: Port Scanner ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>

#define MAX_THREADS 100
#define PORT_RANGE_START 1
#define PORT_RANGE_END 65535

typedef struct {
    char *ip_address;
    int port;
} scan_args;

void *scan_port(void *args) {
    scan_args *scan = (scan_args *)args;
    int sock;
    struct sockaddr_in server;

    // Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        pthread_exit(NULL);
    }

    server.sin_family = AF_INET;
    server.sin_port = htons(scan->port);
    inet_pton(AF_INET, scan->ip_address, &server.sin_addr);

    // Attempt to connect
    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) == 0) {
        printf("Port %d: Open\n", scan->port);
    } else {
        printf("Port %d: Closed\n", scan->port);
    }

    close(sock);
    pthread_exit(NULL);
}

void scan_ports(char *ip_address) {
    pthread_t threads[MAX_THREADS];
    scan_args args[MAX_THREADS];
    int thread_count = 0;

    for (int port = PORT_RANGE_START; port <= PORT_RANGE_END; port++) {
        if (thread_count >= MAX_THREADS) {
            for (int i = 0; i < thread_count; i++) {
                pthread_join(threads[i], NULL);
            }
            thread_count = 0; // Reset thread count for next batch
        }

        args[thread_count].ip_address = ip_address;
        args[thread_count].port = port;

        if (pthread_create(&threads[thread_count], NULL, scan_port, &args[thread_count]) != 0) {
            perror("Failed to create thread");
            exit(EXIT_FAILURE);
        }
        
        thread_count++;
    }

    // Wait for remaining threads
    for (int i = 0; i < thread_count; i++) {
        pthread_join(threads[i], NULL);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <IP_ADDRESS>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    printf("Scanning ports on %s...\n", argv[1]);
    scan_ports(argv[1]);

    printf("Port scan completed.\n");
    return 0;
}