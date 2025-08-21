//GPT-4o-mini DATASET v1.0 Category: Port Scanner ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <pthread.h>

#define MAX_THREADS 100
#define PORT_RANGE 65535
#define BUFFER_SIZE 1024

typedef struct {
    char *ip_address;
    int port;
} scan_target_t;

void *scan_port(void *target) {
    scan_target_t *scan_target = (scan_target_t *)target;
    int sock;
    struct sockaddr_in server;

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        printf("Socket creation error for IP: %s Port: %d\n", scan_target->ip_address, scan_target->port);
        pthread_exit(NULL);
    }

    server.sin_family = AF_INET;
    server.sin_port = htons(scan_target->port);
    inet_pton(AF_INET, scan_target->ip_address, &server.sin_addr);

    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) == 0) {
        printf("Port %d is open on %s\n", scan_target->port, scan_target->ip_address);
    } else {
        // It's either closed or filtered; ignore
    }

    close(sock);
    pthread_exit(NULL);
}

void start_scan(char *ip_address) {
    pthread_t threads[MAX_THREADS];
    scan_target_t targets[MAX_THREADS];
    int thread_count = 0;

    for (int port = 1; port <= PORT_RANGE; port++) {
        targets[thread_count].ip_address = ip_address;
        targets[thread_count].port = port;

        if (pthread_create(&threads[thread_count], NULL, scan_port, (void *)&targets[thread_count]) != 0) {
            perror("Failed to create thread");
        }
        thread_count++;

        if (thread_count >= MAX_THREADS) {
            for (int i = 0; i < thread_count; i++) {
                pthread_join(threads[i], NULL);
            }
            thread_count = 0; // Reset for the next batch
        }
    }
    
    for (int i = 0; i < thread_count; i++) {
        pthread_join(threads[i], NULL);
    }
}

void display_usage() {
    printf("Usage: ./port_scanner <IP_ADDRESS>\n");
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        display_usage();
        return EXIT_FAILURE;
    }

    char *ip_address = argv[1];
    printf("Starting port scan on %s...\n", ip_address);
    start_scan(ip_address);
    printf("Scan completed!\n");

    return EXIT_SUCCESS;
}