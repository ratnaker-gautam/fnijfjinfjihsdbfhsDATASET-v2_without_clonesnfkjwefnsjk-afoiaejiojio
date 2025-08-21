//GPT-4o-mini DATASET v1.0 Category: Port Scanner ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <pthread.h>

#define MAX_THREADS 1024
#define TIMEOUT 1

typedef struct {
    char *ip_address;
    int start_port;
    int end_port;
    int thread_id;
} scan_params;

void *scan_port(void *args) {
    scan_params *params = (scan_params *)args;
    int sock;
    struct sockaddr_in target;

    for (int port = params->start_port; port <= params->end_port; port++) {
        sock = socket(AF_INET, SOCK_STREAM, 0);
        if (sock < 0) {
            perror("Socket creation failed");
            continue; // If socket creation fails, continue to the next one
        }

        // Setting timeout for the socket
        struct timeval timeout;
        timeout.tv_sec = TIMEOUT;
        timeout.tv_usec = 0;
        setsockopt(sock, SOL_SOCKET, SO_SNDTIMEO, (const char*)&timeout, sizeof(timeout));

        target.sin_family = AF_INET;
        target.sin_port = htons(port);
        target.sin_addr.s_addr = inet_addr(params->ip_address);

        // Attempt to connect
        if (connect(sock, (struct sockaddr*)&target, sizeof(target)) >= 0) {
            printf("Port %d is open on %s\n", port, params->ip_address);
        }

        close(sock);
    }
    return NULL;
}

int main(int argc, char *argv[]) {
    if (argc != 4) {
        fprintf(stderr, "Usage: %s <IP Address> <Start Port> <End Port>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    char *ip_address = argv[1];
    int start_port = atoi(argv[2]);
    int end_port = atoi(argv[3]);

    if (end_port < start_port || start_port < 1 || end_port > 65535) {
        fprintf(stderr, "Port range must be within 1-65535 and start port must be less than end port.\n");
        exit(EXIT_FAILURE);
    }

    int num_threads = end_port - start_port + 1;
    pthread_t thread_ids[MAX_THREADS];

    // Adjusting the number of threads
    int ports_per_thread = num_threads / MAX_THREADS + 1;

    // Launch threads for scanning
    for (int i = 0; i < MAX_THREADS && start_port <= end_port; i++, start_port += ports_per_thread) {
        scan_params *params = (scan_params *)malloc(sizeof(scan_params));
        params->ip_address = ip_address;
        params->start_port = start_port;
        params->end_port = (start_port + ports_per_thread - 1 < end_port) ? start_port + ports_per_thread - 1 : end_port;
        params->thread_id = i;

        pthread_create(&thread_ids[i], NULL, scan_port, (void *)params);
    }

    // Join threads to ensure they complete
    for (int i = 0; i < MAX_THREADS; i++) {
        if (thread_ids[i]) {
            pthread_join(thread_ids[i], NULL);
        }
    }

    printf("Port scan completed on %s\n", ip_address);
    return 0;
}