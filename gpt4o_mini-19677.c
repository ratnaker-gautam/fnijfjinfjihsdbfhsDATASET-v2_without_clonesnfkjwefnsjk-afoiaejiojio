//GPT-4o-mini DATASET v1.0 Category: Port Scanner ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>
#include <time.h>

#define MAX_THREADS 100
#define PORT_RANGE_START 1
#define PORT_RANGE_END 65535

int target_ip;
char *ip_address;
int open_ports[PORT_RANGE_END - PORT_RANGE_START + 1];
int total_open_ports = 0;

void *scan_port(void *port_number) {
    int port = *(int *)port_number;
    int sock;
    struct sockaddr_in server;

    // Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        fprintf(stderr, "Error creating socket\n");
        return NULL;
    }

    // Set timeout for the socket
    struct timeval timeout;
    timeout.tv_sec = 1; // 1 second timeout
    timeout.tv_usec = 0;
    setsockopt(sock, SOL_SOCKET, SO_SNDTIMEO, (const char*)&timeout, sizeof(timeout));

    // Setup sockaddr_in structure
    server.sin_family = AF_INET;
    server.sin_port = htons(port);
    server.sin_addr.s_addr = inet_addr(ip_address);

    // Try connecting to the port
    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) == 0) {
        printf("Port %d is OPEN\n", port);
        open_ports[total_open_ports++] = port;
    }

    close(sock);
    return NULL;
}

void print_usage() {
    printf("Retro Port Scanner - A simple multi-threaded port scanner\n");
    printf("Usage: ./port_scanner <IP_ADDRESS>\n");
    printf("Example: ./port_scanner 192.168.1.1\n");
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        print_usage();
        return 1;
    }

    ip_address = argv[1];
    pthread_t threads[MAX_THREADS];
    int ports[PORT_RANGE_END - PORT_RANGE_START + 1], t;
    int thread_count = 0;

    printf("Starting scan on %s...\n", ip_address);
    
    // Loop through all ports in the defined range
    for (int port = PORT_RANGE_START; port <= PORT_RANGE_END; port++) {
        ports[port - PORT_RANGE_START] = port;

        if (pthread_create(&threads[thread_count], NULL, scan_port, (void*)&ports[port - PORT_RANGE_START]) != 0) {
            fprintf(stderr, "Error creating thread for port %d\n", port);
        }
        
        thread_count++;

        // Limit the number of concurrent threads
        if (thread_count >= MAX_THREADS) {
            for (int i = 0; i < thread_count; i++) {
                pthread_join(threads[i], NULL);
            }
            thread_count = 0;
        }
    }

    // Wait for any remaining threads to finish
    for (int i = 0; i < thread_count; i++) {
        pthread_join(threads[i], NULL);
    }

    // Display the open ports
    printf("\nScan completed! Open ports on %s:\n", ip_address);
    for (int i = 0; i < total_open_ports; i++) {
        printf("%d ", open_ports[i]);
    }
    printf("\nTotal open ports: %d\n", total_open_ports);

    return 0;
}