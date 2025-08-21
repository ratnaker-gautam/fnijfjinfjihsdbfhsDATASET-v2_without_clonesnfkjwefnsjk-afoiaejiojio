//GPT-4o-mini DATASET v1.0 Category: Port Scanner ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>

#define MAX_THREADS 50
#define TARGET_IP "127.0.0.1"
#define PORT_START 1
#define PORT_END 65535

typedef struct {
    int port;
    char *ip_address;
} PortScanTask;

void *scan_port(void *arg) {
    PortScanTask *task = (PortScanTask *)arg;
    int sock;
    struct sockaddr_in target;

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        pthread_exit(NULL);
    }

    // Set up the target's sockaddr_in struct
    target.sin_family = AF_INET;
    target.sin_port = htons(task->port);
    inet_pton(AF_INET, task->ip_address, &target.sin_addr);

    // Attempt to connect to the port
    if (connect(sock, (struct sockaddr *)&target, sizeof(target)) == 0) {
        printf("Port %d is open on %s\n", task->port, task->ip_address);
    }

    // Close the socket
    close(sock);
    pthread_exit(NULL);
}

int main() {
    pthread_t threads[MAX_THREADS];
    PortScanTask tasks[MAX_THREADS];
    int thread_count = 0;

    printf("====================================\n");
    printf("    Welcome to the C Port Scanner!  \n");
    printf("====================================\n");
    printf("Scanning ports from %d to %d on %s...\n", PORT_START, PORT_END, TARGET_IP);

    for (int port = PORT_START; port <= PORT_END; port++) {
        tasks[thread_count].port = port;
        tasks[thread_count].ip_address = TARGET_IP;

        // Create thread for each port
        if (pthread_create(&threads[thread_count], NULL, scan_port, (void *)&tasks[thread_count]) != 0) {
            perror("Failed to create thread");
        }

        thread_count++;

        // Join threads to avoid overflowing thread limit
        if (thread_count >= MAX_THREADS) {
            for (int i = 0; i < thread_count; i++) {
                pthread_join(threads[i], NULL);
            }
            thread_count = 0; // Reset for the next batch
        }
    }

    // Join all remaining threads
    for (int i = 0; i < thread_count; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("====================================\n");
    printf("    Scanning finished!              \n");
    printf("====================================\n");
    return 0;
}