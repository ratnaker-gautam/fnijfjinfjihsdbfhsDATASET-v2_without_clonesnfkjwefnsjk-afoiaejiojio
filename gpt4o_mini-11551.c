//GPT-4o-mini DATASET v1.0 Category: Port Scanner ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>

#define MAX_PORT 65535
#define MIN_PORT 1
#define NUM_THREADS 100

int open_ports[MAX_PORT];
int total_ports = 0;
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

void* scan_port(void* arg) {
    int port = *((int*)arg);
    int sockfd;
    struct sockaddr_in server_addr;
    
    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Socket creation failed");
        pthread_exit(NULL);
    }
    
    // Configure server address struct
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    server_addr.sin_addr.s_addr = INADDR_ANY;  // Use any address for the client

    // Attempt to connect
    if (connect(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr)) == 0) {
        // If connected, mark the port as open
        pthread_mutex_lock(&mutex);
        open_ports[total_ports++] = port;
        pthread_mutex_unlock(&mutex);
    }

    // Close the socket
    close(sockfd);
    pthread_exit(NULL);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <IP_ADDRESS>\n", argv[0]);
        return 1;
    }

    const char *ip_address = argv[1];

    pthread_t threads[NUM_THREADS];
    int port_range[NUM_THREADS];
    int thread_count = 0;

    printf("Scanning ports on %s...\n", ip_address);

    for (int port = MIN_PORT; port <= MAX_PORT; port++) {
        port_range[thread_count] = port;

        // Create a thread to scan the port
        if (pthread_create(&threads[thread_count], NULL, scan_port, (void*)&port_range[thread_count]) != 0) {
            perror("Failed to create thread");
        }

        thread_count++;

        // Join threads when we reach the number of threads limit
        if (thread_count >= NUM_THREADS) {
            for (int i = 0; i < NUM_THREADS; i++) {
                pthread_join(threads[i], NULL);
            }
            thread_count = 0;
        }
    }

    // Join any remaining threads
    for (int i = 0; i < thread_count; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Open ports:\n");
    for (int i = 0; i < total_ports; i++) {
        printf("%d ", open_ports[i]);
    }
    printf("\n");

    return 0;
}