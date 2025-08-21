//GPT-4o-mini DATASET v1.0 Category: Port Scanner ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>

#define MAX_PORT 65535
#define THREAD_COUNT 100

typedef struct {
    char *ip_address;
    int port;
} port_scan_args;

// Function to check if the port is open
void* scan_port(void *args) {
    port_scan_args *scanArgs = (port_scan_args *)args;
    int sock;
    struct sockaddr_in server;

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        pthread_exit(NULL);
    }

    // Set timeout for the socket
    struct timeval timeout;
    timeout.tv_sec = 1;  // 1 second timeout
    timeout.tv_usec = 0;
    setsockopt(sock, SOL_SOCKET, SO_SNDTIMEO, (const char*)&timeout, sizeof(timeout));

    // Prepare the sockaddr_in structure
    server.sin_family = AF_INET;
    server.sin_port = htons(scanArgs->port);
    inet_pton(AF_INET, scanArgs->ip_address, &server.sin_addr);

    // Attempt to connect to the server
    int connection_status = connect(sock, (struct sockaddr *)&server, sizeof(server));

    // Check if the port is open
    if (connection_status == 0) {
        printf("Port %d is open on %s!\n", scanArgs->port, scanArgs->ip_address);
    } else {
        // Uncomment this for debugging to see closed ports: 
        // printf("Port %d is closed on %s.\n", scanArgs->port, scanArgs->ip_address);
    }

    close(sock);
    pthread_exit(NULL);
}

// Function to initiate port scanning
void scan_ports(const char *ip_address) {
    pthread_t threads[THREAD_COUNT];
    port_scan_args args[THREAD_COUNT];
    int port_count = 0;

    for (int port = 1; port <= MAX_PORT; port++) {
        args[port_count].ip_address = (char *)ip_address;
        args[port_count].port = port;

        if (pthread_create(&threads[port_count], NULL, scan_port, (void *)&args[port_count]) != 0) {
            perror("Failed to create thread");
            exit(EXIT_FAILURE);
        }

        port_count++;

        // Wait for threads occasionally to avoid overwhelming the system
        if (port_count >= THREAD_COUNT) {
            for (int i = 0; i < THREAD_COUNT; i++) {
                pthread_join(threads[i], NULL);
            }
            port_count = 0;  // Reset the counter
        }
    }

    // Join any remaining threads
    for (int i = 0; i < port_count; i++) {
        pthread_join(threads[i], NULL);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <ip_address>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    printf("🌟✨ Starting the Exciting Port Scanner! 🌍\n");
    printf("🔍 Scanning IP Address: %s\n", argv[1]);

    scan_ports(argv[1]);

    printf("🎉✨ Scan completed! Check the above results! 🎉✨\n");
    return 0;
}