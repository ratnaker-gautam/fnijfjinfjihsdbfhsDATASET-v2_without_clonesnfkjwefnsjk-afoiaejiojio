//GPT-4o-mini DATASET v1.0 Category: Port Scanner ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <pthread.h>

#define MAX_THREADS 100
#define PORT_RANGE 100
#define TIMEOUT 1

typedef struct {
    char *ip_address;
    int port;
    int *found_ports;
} ScanData;

void *scan_port(void *arg) {
    ScanData *data = (ScanData *)arg;
    int sock;
    struct sockaddr_in server;

    // Create socket
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket creation failed");
        pthread_exit(NULL);
    }

    // Set timeout options
    struct timeval timeout;
    timeout.tv_sec = TIMEOUT;
    timeout.tv_usec = 0;
    setsockopt(sock, SOL_SOCKET, SO_SNDTIMEO, (const char*)&timeout, sizeof(timeout));
    setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, (const char*)&timeout, sizeof(timeout));

    // Configure server structure
    server.sin_family = AF_INET;
    server.sin_port = htons(data->port);
    inet_pton(AF_INET, data->ip_address, &server.sin_addr);

    // Attempt to connect
    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) == 0) {
        printf("Port %d is open\n", data->port);
        *(data->found_ports) = 1; // Set the flag to indicate the port is open
    }

    close(sock);
    pthread_exit(NULL);
}

void scan_ports(const char *ip_address) {
    pthread_t threads[PORT_RANGE];
    ScanData data[PORT_RANGE];
    int found_ports[PORT_RANGE] = {0};
    
    for (int port = 1; port <= PORT_RANGE; port++) {
        data[port - 1].ip_address = (char *)ip_address;
        data[port - 1].port = port;
        data[port - 1].found_ports = &found_ports[port - 1];

        // Create thread for scanning port
        if (pthread_create(&threads[port - 1], NULL, scan_port, (void *)&data[port - 1]) != 0) {
            perror("Failed to create thread");
        }
    }

    // Wait for all threads to finish
    for (int port = 1; port <= PORT_RANGE; port++) {
        pthread_join(threads[port - 1], NULL);
    }

    printf("\nScan complete for %s. Open ports:\n", ip_address);
    for (int port = 1; port <= PORT_RANGE; port++) {
        if (found_ports[port - 1]) {
            printf("Port %d is open\n", port);
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <IP address>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    printf("Starting port scan for %s...\n", argv[1]);
    scan_ports(argv[1]);
    return 0;
}