//GPT-4o-mini DATASET v1.0 Category: Port Scanner ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <pthread.h>

#define MAX_THREADS 100
#define TIMEOUT 1
#define HOSTNAME_LENGTH 256
#define MAX_PORT 65535

typedef struct {
    char *hostname;
    int port;
} PortScanData;

// Function to check if a port is open
void *check_port(void *data) {
    PortScanData *port_data = (PortScanData *)data;
    int sock;
    struct sockaddr_in server;

    // Create a socket
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket creation failed");
        pthread_exit(NULL);
    }

    // Set socket timeout
    struct timeval tv;
    tv.tv_sec = TIMEOUT;
    tv.tv_usec = 0;
    setsockopt(sock, SOL_SOCKET, SO_SNDTIMEO, (const char*)&tv, sizeof tv);
    setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, (const char*)&tv, sizeof tv);

    // Prepare the sockaddr_in structure
    server.sin_family = AF_INET;
    server.sin_port = htons(port_data->port);
    server.sin_addr.s_addr = inet_addr(port_data->hostname);
    
    // Attempt to connect to the port
    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) >= 0) {
        printf("Port %d is open on %s\n", port_data->port, port_data->hostname);
    }
    close(sock);
    pthread_exit(NULL);
}

// Main function to initiate port scanning
int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <hostname>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    char *hostname = argv[1];
    pthread_t threads[MAX_THREADS];
    PortScanData portdata[MAX_THREADS];

    printf("Starting port scan on %s...\n", hostname);

    int thread_count = 0;

    // Loop through ports from 1 to MAX_PORT
    for (int port = 1; port <= MAX_PORT; port++) {
        if (thread_count >= MAX_THREADS) {
            // Wait for all threads to finish if we hit the max number of threads
            for (int j = 0; j < thread_count; j++) {
                pthread_join(threads[j], NULL);
            }
            thread_count = 0; // Reset thread count for next batch
        }

        // Prepare data for the thread
        portdata[thread_count].hostname = hostname;
        portdata[thread_count].port = port;

        // Create a new thread for the port check
        pthread_create(&threads[thread_count], NULL, check_port, (void *)&portdata[thread_count]);
        thread_count++;
    }

    // Wait for any remaining threads to finish
    for (int j = 0; j < thread_count; j++) {
        pthread_join(threads[j], NULL);
    }

    printf("Port scan completed on %s.\n", hostname);
    return 0;
}