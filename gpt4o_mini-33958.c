//GPT-4o-mini DATASET v1.0 Category: Port Scanner ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <unistd.h>

#define MAX_PORTS 65535
#define THREAD_COUNT 100

typedef struct {
    char *hostname;
    int start_port;
    int end_port;
} ScanArgs;

void *scan_port(void *arg) {
    int sock;
    struct sockaddr_in target;
    ScanArgs *args = (ScanArgs *)arg;
    
    // Create a socket
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket creation failed");
        return NULL;
    }

    for (int port = args->start_port; port <= args->end_port; port++) {
        // Configure target address
        target.sin_family = AF_INET;
        target.sin_port = htons(port);
        inet_pton(AF_INET, args->hostname, &target.sin_addr);

        // Try connecting to port
        if (connect(sock, (struct sockaddr *)&target, sizeof(target)) == 0) {
            printf("Port %d is open on %s\n", port, args->hostname);
        }

        // Clean up for the next iteration
        close(sock);
        sock = socket(AF_INET, SOCK_STREAM, 0); // Recreate socket to avoid issues
        if (sock < 0) {
            perror("Socket creation failed");
            return NULL;
        }
    }

    close(sock);
    return NULL;
}

void initialize_scan(char *hostname, int start_port, int end_port) {
    pthread_t threads[THREAD_COUNT];
    int ports_per_thread = (end_port - start_port + 1) / THREAD_COUNT;
    
    // Create threads to scan ports
    for (int i = 0; i < THREAD_COUNT; i++) {
        ScanArgs *args = malloc(sizeof(ScanArgs));
        args->hostname = hostname;
        args->start_port = start_port + (i * ports_per_thread);
        args->end_port = (i == THREAD_COUNT - 1) ? end_port : (start_port + ((i + 1) * ports_per_thread) - 1);
        
        pthread_create(&threads[i], NULL, scan_port, args);
    }

    // Wait for all threads to complete
    for (int i = 0; i < THREAD_COUNT; i++) {
        pthread_join(threads[i], NULL);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 4) {
        fprintf(stderr, "Usage: %s <hostname> <start_port> <end_port>\n", argv[0]);
        return EXIT_FAILURE;
    }

    char *hostname = argv[1];
    int start_port = atoi(argv[2]);
    int end_port = atoi(argv[3]);

    // Ensure the port range is valid
    if (start_port < 0 || end_port > MAX_PORTS || start_port > end_port) {
        fprintf(stderr, "Error: Invalid port range.\n");
        return EXIT_FAILURE;
    }

    printf("Initiating port scan on %s from port %d to %d...\n", hostname, start_port, end_port);
    initialize_scan(hostname, start_port, end_port);
    printf("Port scan completed.\n");

    return EXIT_SUCCESS;
}