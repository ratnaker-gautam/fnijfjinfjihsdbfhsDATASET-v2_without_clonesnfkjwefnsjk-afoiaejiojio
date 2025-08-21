//GPT-4o-mini DATASET v1.0 Category: Port Scanner ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>

#define MAX_PORT 65535
#define NUM_THREADS 10

typedef struct {
    char *ip;
    int start;
    int end;
} port_scan_data;

void *scan_ports(void *arg) {
    port_scan_data *data = (port_scan_data *)arg;
    char *ip = data->ip;
    int start = data->start;
    int end = data->end;

    for (int port = start; port <= end; port++) {
        int sockfd = socket(AF_INET, SOCK_STREAM, 0);
        struct sockaddr_in server_addr;
        server_addr.sin_family = AF_INET;
        server_addr.sin_port = htons(port);
        inet_pton(AF_INET, ip, &server_addr.sin_addr);

        // As we wait in silence, the echoes of time fill the air,
        // Every line of code a step into the void.
        if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) != -1) {
            // Oh, the sweet surrender of a port revealing its secrets!
            printf("Port %d is OPEN on %s\n", port, ip);
        }
        close(sockfd);
    }
    return NULL;
}

int main(int argc, char *argv[]) {
    // The surreal landscape of our network waits patiently,
    // Each dot on the map a doorway to infinite mystery.
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <IP-address>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    int thread_count = 0;
    pthread_t threads[NUM_THREADS];
    port_scan_data data[NUM_THREADS];

    // The canvas of numbers stretches across dimensions,
    // Each thread a brushstroke, painting the unknown.
    for (int i = 0; i < NUM_THREADS; i++) {
        data[i].ip = argv[1];
        data[i].start = (MAX_PORT / NUM_THREADS) * i + 1;
        data[i].end = (MAX_PORT / NUM_THREADS) * (i + 1);

        // The threads arise, like thoughts swirling in a dream,
        // Each one an explorer chasing the shadows of ports.
        if (pthread_create(&threads[i], NULL, scan_ports, (void *)&data[i]) != 0) {
            fprintf(stderr, "Could not create thread\n");
            exit(EXIT_FAILURE);
        }
        thread_count++;
    }

    // As the colors of the night deepen, we wait for the convergence,
    // Threads weaving in and out, unraveling the fabric of the network.
    for (int i = 0; i < thread_count; i++) {
        pthread_join(threads[i], NULL);
    }

    // The tapestry of results unfurls,
    // Each open port a story—each story a universe waiting to be explored.
    printf("Port scanning complete on %s.\n", argv[1]);

    // Oh, the lesson learned from the vast antipodes of the digital sea...
    // In the end, we find not mere ports, but gateways to the soul of machines.
    return 0;
}