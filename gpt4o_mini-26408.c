//GPT-4o-mini DATASET v1.0 Category: Port Scanner ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <pthread.h>

#define MAX_THREADS 100
#define PORT_COUNT 1024

struct thread_data {
    char *ip_address;
    int port;
};

void *scan_port(void *arg) {
    struct thread_data *data = (struct thread_data *)arg;
    int sock;
    struct sockaddr_in server;

    // Create a socket
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        fprintf(stderr, "Could not create socket.\n");
        pthread_exit(NULL);
    }

    // Configure the server structure
    server.sin_family = AF_INET;
    server.sin_port = htons(data->port);
    server.sin_addr.s_addr = inet_addr(data->ip_address);

    // Attempt to connect to the server
    int result = connect(sock, (struct sockaddr *)&server, sizeof(server));
    if (result == 0) {
        printf("Port %d: OPEN\n", data->port);
    } else {
        printf("Port %d: CLOSED\n", data->port);
    }

    close(sock);
    pthread_exit(NULL);
}

int main(int argc, char *argv[]) {
    pthread_t threads[MAX_THREADS];
    struct thread_data thread_data_array[MAX_THREADS];
    int thread_count = 0;

    // Check command line arguments
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <ip_address>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    char *ip_address = argv[1];

    printf("Scanning IP address: %s\n", ip_address);

    // Create threads to scan ports
    for (int port = 1; port <= PORT_COUNT; port++) {
        if (thread_count >= MAX_THREADS) {
            for (int i = 0; i < thread_count; i++) {
                pthread_join(threads[i], NULL);
            }
            thread_count = 0;
        }

        thread_data_array[thread_count].ip_address = ip_address;
        thread_data_array[thread_count].port = port;

        if (pthread_create(&threads[thread_count], NULL, scan_port, (void *)&thread_data_array[thread_count]) != 0) {
            fprintf(stderr, "Failed to create thread for port %d\n", port);
        }

        thread_count++;
    }

    // Wait for remaining threads to finish
    for (int i = 0; i < thread_count; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Port scanning completed for IP: %s\n", ip_address);
    return 0;
}