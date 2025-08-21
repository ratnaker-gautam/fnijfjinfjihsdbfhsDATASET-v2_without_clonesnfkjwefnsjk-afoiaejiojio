//GPT-4o-mini DATASET v1.0 Category: Port Scanner ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>

#define START_PORT 1
#define END_PORT 1024
#define MAX_THREADS 200

int open_ports[END_PORT - START_PORT + 1];
int port_count = 0;
pthread_mutex_t mutex;

void *scan_port(void *arg) {
    int port = *((int *)arg);
    struct sockaddr_in server;
    int sock;

    // Create a new socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        return NULL;
    }

    server.sin_family = AF_INET;
    server.sin_port = htons(port);
    server.sin_addr.s_addr = inet_addr("127.0.0.1"); // Scan localhost

    // Attempt to connect
    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) == 0) {
        // Connection was successful, port is open
        pthread_mutex_lock(&mutex);
        open_ports[port_count++] = port;
        pthread_mutex_unlock(&mutex);
    }

    close(sock);
    return NULL;
}

int main() {
    pthread_t threads[MAX_THREADS];
    int port_numbers[MAX_THREADS];
    int thread_count = 0;

    pthread_mutex_init(&mutex, NULL);

    printf("### Retro Port Scanner ###\n");
    printf("Scanning localhost from port %d to %d...\n", START_PORT, END_PORT);

    // Scan ports in a loop
    for (int port = START_PORT; port <= END_PORT; port++) {
        port_numbers[thread_count] = port;

        if (pthread_create(&threads[thread_count], NULL, scan_port, &port_numbers[thread_count]) != 0) {
            fprintf(stderr, "Failed to create thread for port %d\n", port);
            continue;
        }

        thread_count++;
        
        // Limit the maximum number of threads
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

    pthread_mutex_destroy(&mutex);

    // Output the results
    printf("\nOpen ports:\n");
    for (int i = 0; i < port_count; i++) {
        printf("Port %d is open\n", open_ports[i]);
    }

    printf("### Scan Complete ###\n");
    return 0;
}