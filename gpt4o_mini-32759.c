//GPT-4o-mini DATASET v1.0 Category: Port Scanner ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <pthread.h>

#define MAX_THREADS 100
#define PORT_RANGE 65535
#define TARGET_IP "127.0.0.1" // Change this to the target IP if needed.

typedef struct {
    int port;
    char *ip_address;
} port_scanner_args;

void* scan_port(void *args) {
    port_scanner_args *portArgs = (port_scanner_args *)args;
    int sock;
    struct sockaddr_in server;
    int result;

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        pthread_exit(NULL);
    }

    server.sin_family = AF_INET;
    server.sin_addr.s_addr = inet_addr(portArgs->ip_address);
    server.sin_port = htons(portArgs->port);

    result = connect(sock, (struct sockaddr*)&server, sizeof(server));

    if (result == 0) {
        printf("Port %d is open!\n", portArgs->port);
    } else {
        // If the connection fails, the port is closed
        // but we still need to check the specific error.
        if (result != -1) {
            perror("Connect failed");
        }
    }

    close(sock);
    pthread_exit(NULL);
}

void scan_ports(char *ip_address) {
    pthread_t threads[MAX_THREADS];
    port_scanner_args portArgs[MAX_THREADS];
    int thread_count = 0;

    for (int port = 1; port <= PORT_RANGE; port++) {
        if (thread_count >= MAX_THREADS) {
            for (int j = 0; j < thread_count; j++) {
                pthread_join(threads[j], NULL);
            }
            thread_count = 0; // Reset the count for the next batch.
        }

        portArgs[thread_count].port = port;
        portArgs[thread_count].ip_address = ip_address;

        if (pthread_create(&threads[thread_count], NULL, scan_port, (void *)&portArgs[thread_count]) != 0) {
            fprintf(stderr, "Failed to create thread for port %d\n", port);
        }
        thread_count++;
    }

    // Wait for remaining threads to finish
    for (int j = 0; j < thread_count; j++) {
        pthread_join(threads[j], NULL);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <IP address>\n", argv[0]);
        return EXIT_FAILURE;
    }

    char *ip_address = argv[1];
    printf("Starting scan on %s...\n", ip_address);
    
    scan_ports(ip_address);

    printf("Scanning completed!\n");
    return EXIT_SUCCESS;
}