//GPT-4o-mini DATASET v1.0 Category: Port Scanner ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <pthread.h>

#define MAX_PORT 65535
#define MIN_PORT 1
#define NUM_THREADS 100

typedef struct {
    char *ip_address;
    int port;
} port_scan_args;

void* scan_port(void* args) {
    port_scan_args *scan_args = (port_scan_args *)args;
    int sock;
    struct sockaddr_in server;

    // Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        return NULL;
    }

    server.sin_family = AF_INET;
    server.sin_port = htons(scan_args->port);
    server.sin_addr.s_addr = inet_addr(scan_args->ip_address);

    // Try to connect
    if (connect(sock, (struct sockaddr*)&server, sizeof(server)) == 0) {
        printf("Port %d is open\n", scan_args->port);
    }
    close(sock);
    return NULL;
}

void scan_ports(char *ip_address) {
    pthread_t threads[NUM_THREADS];
    port_scan_args args[NUM_THREADS];
    int port_count = 0;

    for (int port = MIN_PORT; port <= MAX_PORT; port++) {
        args[port_count].ip_address = ip_address;
        args[port_count].port = port;

        // Create a thread for scanning
        if (pthread_create(&threads[port_count], NULL, scan_port, (void*)&args[port_count]) != 0) {
            perror("Failed to create thread");
            exit(EXIT_FAILURE);
        }

        port_count++;
        // Limit threads to a maximum number
        if (port_count >= NUM_THREADS) {
            for (int i = 0; i < port_count; i++) {
                pthread_join(threads[i], NULL);
            }
            port_count = 0; // Reset count for next batch
        }
    }

    // Join remaining threads
    for (int i = 0; i < port_count; i++) {
        pthread_join(threads[i], NULL);
    }
}

void print_usage(char *program_name) {
    printf("Usage: %s <ip_address>\n", program_name);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        print_usage(argv[0]);
        exit(EXIT_FAILURE);
    }

    // Scan the provided IP address
    char *ip_address = argv[1];
    printf("Scanning ports for IP: %s\n", ip_address);
    scan_ports(ip_address);

    printf("Port scanning completed.\n");
    return 0;
}