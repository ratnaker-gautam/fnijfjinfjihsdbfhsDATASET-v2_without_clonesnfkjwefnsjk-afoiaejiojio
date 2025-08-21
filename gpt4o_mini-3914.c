//GPT-4o-mini DATASET v1.0 Category: Port Scanner ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>
#include <netdb.h>

#define MAX_THREADS 100
#define MAX_PORT 65535
#define MIN_PORT 1

typedef struct {
    char *ip_address;
    int port;
} port_scan_data;

void *scan_port(void *arg) {
    port_scan_data *data = (port_scan_data *)arg;

    int sock;
    struct sockaddr_in server;
    
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        fprintf(stderr, "Could not create socket\n");
        return NULL;
    }

    server.sin_addr.s_addr = inet_addr(data->ip_address);
    server.sin_family = AF_INET;
    server.sin_port = htons(data->port);

    // Set timeout for the socket
    struct timeval timeout;
    timeout.tv_sec = 1;
    timeout.tv_usec = 0;
    setsockopt(sock, SOL_SOCKET, SO_SNDTIMEO, &timeout, sizeof(timeout));

    int connection_status = connect(sock, (struct sockaddr *)&server, sizeof(server));
    
    if (connection_status == 0) {
        printf("Port %d is open on %s\n", data->port, data->ip_address);
    } else {
        // Uncomment to print closed ports
        // printf("Port %d is closed on %s\n", data->port, data->ip_address);
    }

    close(sock);
    return NULL;
}

void scan_ports(char *ip_address) {
    pthread_t threads[MAX_THREADS];
    port_scan_data data[MAX_THREADS];
    int thread_count = 0;

    for (int port = MIN_PORT; port <= MAX_PORT; port++) {
        // Prepare the data for the thread
        data[thread_count].ip_address = ip_address;
        data[thread_count].port = port;

        // Create a thread for the port scan
        if (pthread_create(&threads[thread_count], NULL, scan_port, (void *)&data[thread_count]) != 0) {
            fprintf(stderr, "Error creating thread for port %d\n", port);
        }

        thread_count++;
        if (thread_count >= MAX_THREADS) {
            // Wait for all threads to finish before creating more
            for (int i = 0; i < thread_count; i++) {
                pthread_join(threads[i], NULL);
            }
            thread_count = 0; // Reset for the next batch
        }
    }

    // Wait for any remaining threads to finish
    for (int i = 0; i < thread_count; i++) {
        pthread_join(threads[i], NULL);
    }
}

void display_banner() {
    printf("=========================================\n");
    printf("         Custom C Port Scanner          \n");
    printf("=========================================\n");
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <IP address>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    display_banner();
    char *ip_address = argv[1];
    
    // Start the port scanning
    scan_ports(ip_address);

    printf("Port scanning completed for %s\n", ip_address);
    return 0;
}