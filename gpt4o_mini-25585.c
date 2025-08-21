//GPT-4o-mini DATASET v1.0 Category: Port Scanner ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <pthread.h>

#define MAX_THREADS 50
#define PORT_RANGE_START 1
#define PORT_RANGE_END 65535

typedef struct {
    char *ip;
    int port;
} ScanParams;

void *portScan(void *args);
void printUsage(const char *progName);

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printUsage(argv[0]);
        return EXIT_FAILURE;
    }

    char *targetIP = argv[1];
    pthread_t threads[MAX_THREADS];
    ScanParams params[MAX_THREADS];
    int portCount = 0;

    // Create threads for port scanning
    for (int port = PORT_RANGE_START; port <= PORT_RANGE_END && portCount < MAX_THREADS; port++) {
        params[portCount].ip = targetIP;
        params[portCount].port = port;

        if (pthread_create(&threads[portCount], NULL, portScan, &params[portCount]) != 0) {
            perror("Failed to create thread");
            return EXIT_FAILURE;
        }
        portCount++;
        usleep(100); // Sleep to avoid overwhelming the system
    }

    // Wait for all threads to complete
    for (int i = 0; i < portCount; i++) {
        pthread_join(threads[i], NULL);
    }

    return EXIT_SUCCESS;
}

void *portScan(void *args) {
    ScanParams *scanParams = (ScanParams *)args;
    int sock;
    struct sockaddr_in server;

    // Create socket
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket creation failed");
        pthread_exit(NULL);
    }

    server.sin_family = AF_INET;
    server.sin_port = htons(scanParams->port);
    
    // Convert IPv4 and IPv6 addresses from text to binary form
    if (inet_pton(AF_INET, scanParams->ip, &server.sin_addr) <= 0) {
        perror("Invalid address or Address not supported");
        close(sock);
        pthread_exit(NULL);
    }

    // Try to connect to the specified port
    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) == 0) {
        printf("Port %d: Open\n", scanParams->port);
    } else {
        // Uncomment the following line for verbose output
        // printf("Port %d: Closed\n", scanParams->port);
    }

    close(sock);
    pthread_exit(NULL);
}

void printUsage(const char *progName) {
    printf("Usage: %s <IP_ADDRESS>\n", progName);
    printf("Example: %s 192.168.1.1\n", progName);
}