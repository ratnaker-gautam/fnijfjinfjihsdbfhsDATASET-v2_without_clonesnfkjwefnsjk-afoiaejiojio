//GPT-4o-mini DATASET v1.0 Category: Port Scanner ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <pthread.h>
#include <time.h>

#define MAX_THREADS 100
#define TIMEOUT 1

typedef struct {
    char *ip;
    int port;
} scan_args;

void *scan_port(void *args) {
    scan_args *scan = (scan_args *)args;
    int sock;
    struct sockaddr_in server;
    char *ip = scan->ip;
    int port = scan->port;

    // Create a socket
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Could not create socket");
        pthread_exit(NULL);
    }

    // Set socket options for timeout
    struct timeval timeout;
    timeout.tv_sec = TIMEOUT;
    timeout.tv_usec = 0;
    setsockopt(sock, SOL_SOCKET, SO_SNDTIMEO, (const char*)&timeout, sizeof(timeout));
    setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, (const char*)&timeout, sizeof(timeout));

    // Configure server address
    server.sin_family = AF_INET;
    server.sin_port = htons(port);
    server.sin_addr.s_addr = inet_addr(ip);

    // Initiate connection
    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) >= 0) {
        printf("Port %d is open on %s\n", port, ip);
    }

    // Close the socket
    close(sock);
    pthread_exit(NULL);
}

void scan_ports(char *ip) {
    pthread_t threads[MAX_THREADS];
    scan_args args[MAX_THREADS];
    int thread_count = 0;

    for (int port = 1; port <= 65535; port++) {
        if (thread_count >= MAX_THREADS) {
            // Wait for threads to finish
            for (int i = 0; i < thread_count; i++) {
                pthread_join(threads[i], NULL);
            }
            thread_count = 0; // Reset thread count
        }

        args[thread_count].ip = ip;
        args[thread_count].port = port;

        // Create a thread to scan the port
        if (pthread_create(&threads[thread_count], NULL, scan_port, (void*)&args[thread_count]) != 0) {
            perror("Failed to create thread");
            exit(EXIT_FAILURE);
        }

        thread_count++;
    }

    // Wait for any remaining threads
    for (int i = 0; i < thread_count; i++) {
        pthread_join(threads[i], NULL);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <IP_ADDRESS>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    char *ip_address = argv[1];

    // Validate IP address format (simple validation)
    struct sockaddr_in sa;
    int result = inet_pton(AF_INET, ip_address, &(sa.sin_addr));
    if (result <= 0) {
        fprintf(stderr, "Invalid IP address format: %s\n", ip_address);
        exit(EXIT_FAILURE);
    }

    printf("Starting port scan on %s...\n", ip_address);
    
    // Start scanning ports
    clock_t start_time = clock();
    scan_ports(ip_address);
    clock_t end_time = clock();
    
    double time_spent = (double)(end_time - start_time) / CLOCKS_PER_SEC;
    printf("Port scan completed in %.2f seconds.\n", time_spent);

    return 0;
}