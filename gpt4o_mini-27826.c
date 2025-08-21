//GPT-4o-mini DATASET v1.0 Category: Port Scanner ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>
#include <netinet/in.h>

#define MAX_THREADS 50
#define TIMEOUT 1

int open_ports[1024]; // array to hold open ports
int total_open_ports = 0; // count of open ports

void *scan_port(void *arg) {
    int port = *((int *)arg);
    int sockfd;
    struct sockaddr_in server;
    
    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Socket creation failed");
        return NULL;
    }
    
    // Set socket options to set timeout
    struct timeval tv;
    tv.tv_sec = TIMEOUT;  // seconds
    tv.tv_usec = 0;       // microseconds
    setsockopt(sockfd, SOL_SOCKET, SO_SNDTIMEO, (const char*)&tv, sizeof tv);
    
    // Set up the server structure
    server.sin_family = AF_INET;
    server.sin_port = htons(port);
    server.sin_addr.s_addr = inet_addr("127.0.0.1"); // scan localhost

    // Try to connect
    if (connect(sockfd, (struct sockaddr *)&server, sizeof(server)) == 0) {
        open_ports[total_open_ports++] = port; // add to open ports if successful
        printf("Port %d is open\n", port);
    }

    close(sockfd); // Close the socket
    return NULL;
}

int main() {
    pthread_t threads[MAX_THREADS];
    int ports[MAX_THREADS];
    int thread_count = 0;
    
    // Scan ports from 1 to 1024
    for (int port = 1; port <= 1024; port++) {
        ports[thread_count] = port; 
        if (pthread_create(&threads[thread_count], NULL, scan_port, &ports[thread_count]) != 0) {
            perror("Failed to create thread");
            return 1;
        }
        thread_count++;
        
        // Create threads in batches to limit the load
        if (thread_count >= MAX_THREADS) {
            for (int i = 0; i < thread_count; i++) {
                pthread_join(threads[i], NULL);
            }
            thread_count = 0; // Reset the thread count
        }
    }

    // Join any remaining threads
    for (int i = 0; i < thread_count; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Scanning complete! Open ports found: ");
    for (int i = 0; i < total_open_ports; i++) {
        printf("%d ", open_ports[i]);
    }
    printf("\n");

    return 0;
}