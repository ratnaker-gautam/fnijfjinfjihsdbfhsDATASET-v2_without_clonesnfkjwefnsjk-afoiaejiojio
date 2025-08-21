//GPT-4o-mini DATASET v1.0 Category: Port Scanner ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <pthread.h>

#define MAX_PORT 65535
#define THREAD_COUNT 100

typedef struct {
    char *ip_address;
    int start_port;
    int end_port;
} scan_params;

void *port_scan(void *params) {
    scan_params *scan = (scan_params *)params;
    int sock;
    struct sockaddr_in server;

    for (int port = scan->start_port; port <= scan->end_port; port++) {
        // Create a socket
        sock = socket(AF_INET, SOCK_STREAM, 0);
        if (sock < 0) {
            perror("Unable to create socket");
            return NULL;
        }

        server.sin_family = AF_INET;
        server.sin_port = htons(port);
        inet_pton(AF_INET, scan->ip_address, &server.sin_addr);

        // Attempt to connect to the port
        if (connect(sock, (struct sockaddr *)&server, sizeof(server)) >= 0) {
            printf("Port %d is open on %s\n", port, scan->ip_address);
        }
        close(sock);
    }

    free(params);
    return NULL;
}

void start_scan(char *ip_address, int port_count) {
    pthread_t threads[THREAD_COUNT];
    int range_size = port_count / THREAD_COUNT;

    for (int i = 0; i < THREAD_COUNT; i++) {
        scan_params *params = malloc(sizeof(scan_params));
        params->ip_address = ip_address;
        params->start_port = i * range_size + 1;  // Start from 1
        params->end_port = (i == THREAD_COUNT - 1) ? port_count : (i + 1) * range_size;

        // Create a new thread for port scanning
        if (pthread_create(&threads[i], NULL, port_scan, params) != 0) {
            perror("Failed to create thread");
            free(params);
            return;
        }
    }

    // Wait for all threads to finish
    for (int i = 0; i < THREAD_COUNT; i++) {
        pthread_join(threads[i], NULL);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <IP Address>\n", argv[0]);
        return 1;
    }

    char *ip_address = argv[1];
    printf("Ah, what a curious case we have here at %s!\n", ip_address);
    
    printf("Commencing the port expedition... Brace yourself!\n");
    start_scan(ip_address, MAX_PORT);
    
    printf("The investigation has concluded! Many suspects remain at large...\n");
    return 0;
}