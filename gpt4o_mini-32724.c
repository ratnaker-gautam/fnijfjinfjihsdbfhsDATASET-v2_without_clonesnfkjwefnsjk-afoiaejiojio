//GPT-4o-mini DATASET v1.0 Category: Port Scanner ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>
#include <pthread.h>

#define MAX_THREADS 1024
#define TIMEOUT 1

typedef struct {
    char *ip;
    int port;
} PortScan;

void *scan_port(void *arg) {
    PortScan *scan_info = (PortScan *)arg;
    int sock;
    struct sockaddr_in server;

    // Create socket
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket creation failed");
        return NULL;
    }

    // Set socket to non-blocking and define timeout
    struct timeval tv;
    tv.tv_sec = TIMEOUT;
    tv.tv_usec = 0;

    setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, (const char*)&tv, sizeof tv);
    setsockopt(sock, SOL_SOCKET, SO_SNDTIMEO, (const char*)&tv, sizeof tv);

    // Prepare sockaddr_in structure
    server.sin_family = AF_INET;
    server.sin_port = htons(scan_info->port);
    inet_pton(AF_INET, scan_info->ip, &server.sin_addr);

    // Attempt to connect
    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) == 0) {
        printf("Port %d is open on %s\n", scan_info->port, scan_info->ip);
    }
    
    close(sock);
    return NULL;
}

void print_usage(const char *program_name) {
    printf("Usage: %s <IP Address>\n", program_name);
    printf("Example: %s 192.168.1.1\n", program_name);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        print_usage(argv[0]);
        return 1;
    }

    char *ip_address = argv[1];
    pthread_t threads[MAX_THREADS];
    PortScan scans[MAX_THREADS];
    int port, thread_count = 0;

    // Scan ports from 1 to 1024
    for (port = 1; port <= 1024; port++) {
        if (thread_count >= MAX_THREADS) {
            for (int i = 0; i < thread_count; i++) {
                pthread_join(threads[i], NULL);
            }
            thread_count = 0;  // Reset for next batch
        }

        scans[thread_count].ip = ip_address;
        scans[thread_count].port = port;

        // Create a new thread for each port scan
        if (pthread_create(&threads[thread_count], NULL, scan_port, &scans[thread_count]) != 0) {
            perror("Failed to create thread");
            return 1;
        }

        thread_count++;
    }

    // Wait for all threads to finish
    for (int i = 0; i < thread_count; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Port scan completed for %s\n", ip_address);
    return 0;
}