//GPT-4o-mini DATASET v1.0 Category: Port Scanner ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <sys/socket.h>
#include <pthread.h>

#define MAX_THREADS 100
#define TIMEOUT 1
#define PORT_RANGE 100

// Structure to hold the host and port information
typedef struct {
    char *ip_address;
    int port;
} ScanInfo;

// Function to create a socket to check the port status
int scan_port(const char *ip, int port) {
    int sock;
    struct sockaddr_in target;
    
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        return -1;
    }

    // Setting up the socket timeout
    struct timeval timeout;
    timeout.tv_sec = TIMEOUT;
    timeout.tv_usec = 0;
    setsockopt(sock, SOL_SOCKET, SO_SNDTIMEO, (const char*)&timeout, sizeof(timeout));

    // Prepare the sockaddr_in structure
    target.sin_family = AF_INET;
    target.sin_port = htons(port);
    inet_pton(AF_INET, ip, &target.sin_addr);

    // Attempt to connect
    if (connect(sock, (struct sockaddr*)&target, sizeof(target)) < 0) {
        close(sock);
        return 0; // Port is closed
    } 
    close(sock);
    return 1; // Port is open
}

// Function to handle each port scanning thread
void *port_scanner(void *arg) {
    ScanInfo *info = (ScanInfo *)arg;
    int result = scan_port(info->ip_address, info->port);
    if (result) {
        printf("Port %d is open on %s\n", info->port, info->ip_address);
    }
    return NULL;
}

// Function to start scanning the specified IP address
void start_scan(const char *ip_address) {
    pthread_t threads[MAX_THREADS];
    ScanInfo scan_info[MAX_THREADS];
    int thread_count = 0;

    // Loop through the desired range of ports
    for (int port = 1; port <= PORT_RANGE; port++) {
        if (thread_count >= MAX_THREADS) {
            for (int i = 0; i < MAX_THREADS; i++) {
                pthread_join(threads[i], NULL);
            }
            thread_count = 0; // Reset thread count
        }

        // Prepare the scan info
        scan_info[thread_count].ip_address = (char *)ip_address;
        scan_info[thread_count].port = port;

        // Create a thread for the current port scan
        if (pthread_create(&threads[thread_count], NULL, port_scanner, &scan_info[thread_count]) != 0) {
            perror("Failed to create thread");
            exit(EXIT_FAILURE);
        }
        thread_count++;
    }

    // Wait for any remaining threads
    for (int i = 0; i < thread_count; i++) {
        pthread_join(threads[i], NULL);
    }
}

// Main function
int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <IP_ADDRESS>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *ip_address = argv[1];
    printf("Scanning ports 1 to %d on %s...\n", PORT_RANGE, ip_address);
    
    // Start the scanning process
    start_scan(ip_address);
    
    printf("Scan completed.\n");
    return EXIT_SUCCESS;
}