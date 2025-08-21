//GPT-4o-mini DATASET v1.0 Category: Port Scanner ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <pthread.h>

#define MAX_PORT 65535
#define MIN_PORT 1
#define THREAD_COUNT 100

typedef struct {
    char *ip_address;
    int start_port;
    int end_port;
} PortScanArgs;

void *scan_port(void *args) {
    PortScanArgs *scan_args = (PortScanArgs *)args;
    int sockfd;
    struct sockaddr_in server_addr;

    for (int port = scan_args->start_port; port <= scan_args->end_port; port++) {
        sockfd = socket(AF_INET, SOCK_STREAM, 0);
        if (sockfd < 0) {
            perror("Socket creation failed");
            return NULL;
        }

        server_addr.sin_family = AF_INET;
        server_addr.sin_port = htons(port);
        server_addr.sin_addr.s_addr = inet_addr(scan_args->ip_address);

        // Set a timeout for the connect operation
        struct timeval timeout;
        timeout.tv_sec = 1;  // 1 second timeout
        timeout.tv_usec = 0;
        setsockopt(sockfd, SOL_SOCKET, SO_SNDTIMEO, (const char*)&timeout, sizeof(timeout));

        // Try to connect
        if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == 0) {
            printf("Port %d is open on %s\n", port, scan_args->ip_address);
        }

        close(sockfd);
    }

    return NULL;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <IP_ADDRESS>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    char *ip_address = argv[1];
    pthread_t threads[THREAD_COUNT];
    PortScanArgs scan_args[THREAD_COUNT];
    int ports_per_thread = (MAX_PORT - MIN_PORT + 1) / THREAD_COUNT;
    
    // Create threads for port scanning
    for (int i = 0; i < THREAD_COUNT; i++) {
        scan_args[i].ip_address = ip_address;
        scan_args[i].start_port = MIN_PORT + i * ports_per_thread;
        scan_args[i].end_port = (i == THREAD_COUNT - 1) ? MAX_PORT : scan_args[i].start_port + ports_per_thread - 1;

        if (pthread_create(&threads[i], NULL, scan_port, (void *)&scan_args[i]) != 0) {
            perror("Failed to create thread");
            exit(EXIT_FAILURE);
        }
    }

    // Join threads after completion
    for (int i = 0; i < THREAD_COUNT; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Port scanning completed on %s\n", ip_address);
    return 0;
}