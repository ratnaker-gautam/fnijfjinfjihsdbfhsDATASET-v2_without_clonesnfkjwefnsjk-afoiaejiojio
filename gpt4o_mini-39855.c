//GPT-4o-mini DATASET v1.0 Category: Port Scanner ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>
#include <pthread.h>

#define MAX_THREADS 1024
#define TIMEOUT 1  // timeout in seconds
#define PORT_RANGE_START 1
#define PORT_RANGE_END 65535

typedef struct {
    char *hostname;
    int port;
} thread_data_t;

void *scan_port(void *arg) {
    thread_data_t *data = (thread_data_t *)arg;
    int sockfd;
    struct sockaddr_in target;

    target.sin_family = AF_INET;
    target.sin_port = htons(data->port);
    inet_pton(AF_INET, data->hostname, &target.sin_addr);

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Socket creation failed");
        return NULL;
    }

    // Setting timeout for the socket
    struct timeval timeout;
    timeout.tv_sec = TIMEOUT;
    timeout.tv_usec = 0;
    setsockopt(sockfd, SOL_SOCKET, SO_SNDTIMEO, (const char*)&timeout, sizeof(timeout));

    // Attempt to connect
    if (connect(sockfd, (struct sockaddr *)&target, sizeof(target)) == 0) {
        printf("Port %d is open\n", data->port);
    } else {
        // Uncomment the next line for verbose output
        // perror("Port scan failed");
    }

    close(sockfd);
    return NULL;
}

void scan_ports(char *hostname) {
    pthread_t threads[MAX_THREADS];
    thread_data_t thread_data[MAX_THREADS];
    int thread_count = 0;

    printf("Scanning host: %s\n", hostname);
    
    for (int port = PORT_RANGE_START; port <= PORT_RANGE_END; port++) {
        if (thread_count >= MAX_THREADS) {
            // Make sure the threads finish before launching new ones
            for (int i = 0; i < thread_count; i++) {
                pthread_join(threads[i], NULL);
            }
            thread_count = 0; // Reset thread count
        }

        thread_data[thread_count].hostname = hostname;
        thread_data[thread_count].port = port;

        if (pthread_create(&threads[thread_count], NULL, scan_port, &thread_data[thread_count]) != 0) {
            perror("Failed to create thread");
            return;
        }
        
        thread_count++;  // Increment thread count
    }

    // Wait for remaining threads to finish
    for (int i = 0; i < thread_count; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Scan completed.\n");
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <hostname>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    // Resolve the hostname to an IP address
    char *hostname = argv[1];
    struct sockaddr_in sa;
    int result = inet_pton(AF_INET, hostname, &sa.sin_addr);
    
    if (result <= 0) {
        // If the input is not an IP address, treat it as a hostname
        printf("Provided hostname is not an IP address. Proceeding with hostname: %s\n", hostname);
        // Additional logic here for DNS resolution can be added if required
    }

    scan_ports(hostname);
    
    return EXIT_SUCCESS;
}