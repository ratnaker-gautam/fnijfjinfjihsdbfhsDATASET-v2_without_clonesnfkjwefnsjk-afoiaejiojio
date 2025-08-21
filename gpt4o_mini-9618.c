//GPT-4o-mini DATASET v1.0 Category: Port Scanner ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_PORT 65535
#define NUM_THREADS 10

typedef struct {
    char *ip;
    int start_port;
    int end_port;
} scan_data_t;

void *scan_ports(void *arg) {
    scan_data_t *data = (scan_data_t *)arg;
    char *ip = data->ip;
    int start_port = data->start_port;
    int end_port = data->end_port;

    for (int port = start_port; port <= end_port; port++) {
        int sockfd = socket(AF_INET, SOCK_STREAM, 0);
        struct sockaddr_in server_addr;

        server_addr.sin_family = AF_INET;
        server_addr.sin_port = htons(port);
        inet_pton(AF_INET, ip, &server_addr.sin_addr);

        // Using non-blocking connect to avoid delays
        int result = connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr));
        if (result == 0) {
            printf("Port %d is OPEN on %s!\n", port, ip);
        }

        close(sockfd);
        usleep(100); // Sleep to prevent overwhelming the target
    }

    return NULL;
}

void start_scan(char *ip) {
    pthread_t threads[NUM_THREADS];
    scan_data_t thread_data[NUM_THREADS];
    int ports_per_thread = MAX_PORT / NUM_THREADS;

    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].ip = ip;
        thread_data[i].start_port = i * ports_per_thread + 1;
        thread_data[i].end_port = (i + 1) * ports_per_thread;

        if (i == NUM_THREADS - 1) {
            thread_data[i].end_port = MAX_PORT; // Ensure last thread covers remaining ports
        }

        pthread_create(&threads[i], NULL, scan_ports, (void *)&thread_data[i]);
    }

    // Wait for all threads to finish
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <IP address>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    char *target_ip = argv[1];

    printf("Starting port scan on %s...\n", target_ip);
    start_scan(target_ip);
    printf("Port scan completed!\n");

    return 0;
}