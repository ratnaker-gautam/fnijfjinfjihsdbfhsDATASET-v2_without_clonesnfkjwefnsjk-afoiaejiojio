//GPT-4o-mini DATASET v1.0 Category: Port Scanner ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define MAX_PORT 65535
#define NUM_THREADS 100

typedef struct {
    char *ip_address;
    int start_port;
    int end_port;
} port_scan_args;

void *scan_ports(void *args) {
    port_scan_args *scan_args = (port_scan_args *)args;
    char *ip = scan_args->ip_address;
    int start = scan_args->start_port;
    int end = scan_args->end_port;

    for (int port = start; port <= end; port++) {
        int sockfd = socket(AF_INET, SOCK_STREAM, 0);
        struct sockaddr_in server_addr;
        server_addr.sin_family = AF_INET;
        server_addr.sin_port = htons(port);
        inet_pton(AF_INET, ip, &server_addr.sin_addr);

        if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == 0) {
            printf("Port %d is open on %s\n", port, ip);
        }
        close(sockfd);
    }
    return NULL;
}

void create_threads(char *ip_address, int total_ports) {
    pthread_t threads[NUM_THREADS];
    port_scan_args args[NUM_THREADS];

    int ports_per_thread = total_ports / NUM_THREADS;
    for (int i = 0; i < NUM_THREADS; i++) {
        args[i].ip_address = ip_address;
        args[i].start_port = i * ports_per_thread + 1;
        args[i].end_port = (i == NUM_THREADS - 1) ? total_ports : (i + 1) * ports_per_thread;

        if (pthread_create(&threads[i], NULL, scan_ports, (void *)&args[i]) != 0) {
            perror("Failed to create thread");
            exit(EXIT_FAILURE);
        }
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }
}

void usage(char *program_name) {
    fprintf(stderr, "Usage: %s <IP Address>\n", program_name);
    exit(EXIT_FAILURE);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        usage(argv[0]);
    }

    char *ip_address = argv[1];

    printf("Scanning IP: %s\n", ip_address);
    create_threads(ip_address, MAX_PORT);

    return 0;
}