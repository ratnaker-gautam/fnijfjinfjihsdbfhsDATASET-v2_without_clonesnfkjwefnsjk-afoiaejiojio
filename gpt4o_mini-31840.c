//GPT-4o-mini DATASET v1.0 Category: Port Scanner ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <sys/socket.h>
#include <pthread.h>

#define MAX_THREADS 100

typedef struct {
    char *hostname;
    int port;
} scan_params;

void *port_scanner(void *params) {
    scan_params *p = (scan_params *)params;
    struct sockaddr_in server;
    
    server.sin_family = AF_INET;
    server.sin_port = htons(p->port);
    server.sin_addr.s_addr = inet_addr(p->hostname);

    // Create socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket Creation Failed");
        pthread_exit(NULL);
    }

    // Set a timeout for the socket operation
    struct timeval timeout;
    timeout.tv_sec = 1; // Timeout after 1 second
    timeout.tv_usec = 0;

    setsockopt(sock, SOL_SOCKET, SO_SNDTIMEO, (const char*)&timeout, sizeof(timeout)); 

    // Attempt to connect to the port
    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) == 0) {
        printf("Port %d is open\n", p->port);
    }
    close(sock);
    pthread_exit(NULL);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <hostname or IP>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    char *hostname = argv[1];
    pthread_t threads[MAX_THREADS];
    scan_params params[MAX_THREADS];

    printf("Scanning ports on %s...\n", hostname);
    
    int thread_count = 0;
    for (int port = 1; port <= 65535; port++) {
        if (thread_count >= MAX_THREADS) {
            // Wait for a thread to finish
            for (int j = 0; j < MAX_THREADS; j++) {
                pthread_join(threads[j], NULL);
            }
            thread_count = 0; // Reset counter after joining threads
        }
        
        // Prepare parameters for the thread
        params[thread_count].hostname = hostname;
        params[thread_count].port = port;

        // Create a new thread for scanning the port
        if (pthread_create(&threads[thread_count], NULL, port_scanner, &params[thread_count]) != 0) {
            perror("Failed to create thread");
            exit(EXIT_FAILURE);
        }
        thread_count++;
    }

    // Wait for remaining threads
    for (int j = 0; j < thread_count; j++) {
        pthread_join(threads[j], NULL);
    }

    printf("Port scanning completed!\n");

    return 0;
}