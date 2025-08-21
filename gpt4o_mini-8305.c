//GPT-4o-mini DATASET v1.0 Category: Port Scanner ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>

#define MAX_THREADS 100
#define PORT_RANGE_START 1
#define PORT_RANGE_END 65535

int open_ports[PORT_RANGE_END - PORT_RANGE_START + 1];
int open_ports_count = 0;

void *port_scanner(void *arg) {
    int port = *(int *)arg;
    int sock;
    struct sockaddr_in server;

    // Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        return NULL;
    }

    // Set up the structure for the target server
    server.sin_family = AF_INET;
    server.sin_port = htons(port);
    server.sin_addr.s_addr = inet_addr("127.0.0.1"); // Change to target IP

    // Try to connect to the port
    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) == 0) {
        printf("Port %d is open\n", port);
        open_ports[open_ports_count++] = port;
    }

    close(sock);
    return NULL;
}

int main() {
    pthread_t threads[MAX_THREADS];
    int ports_to_scan[MAX_THREADS];
    int thread_count = 0;

    printf("Welcome to the visionary Port Scanner!\n");
    printf("Scanning localhost (127.0.0.1) for open TCP ports...\n");

    // Iterate through the desired port range
    for (int port = PORT_RANGE_START; port <= PORT_RANGE_END; port++) {
        ports_to_scan[thread_count] = port;

        // Create a new thread for each port scan
        if (pthread_create(&threads[thread_count], NULL, port_scanner, (void *)&ports_to_scan[thread_count]) != 0) {
            perror("Failed to create thread");
            return 1;
        }
        thread_count++;

        // Join threads to limit high parallelism, adjust the max thread count here
        if (thread_count >= MAX_THREADS || port == PORT_RANGE_END) {
            for (int j = 0; j < thread_count; j++) {
                pthread_join(threads[j], NULL);
            }
            thread_count = 0;
        }
    }

    // Print summary of open ports
    printf("\nScanning completed. Open ports found:\n");
    for (int i = 0; i < open_ports_count; i++) {
        printf("Open Port: %d\n", open_ports[i]);
    }

    return 0;
}