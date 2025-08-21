//GPT-4o-mini DATASET v1.0 Category: Port Scanner ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <pthread.h>

#define MAX_PORT 65535
#define MIN_PORT 1
#define THREADS_COUNT 100

typedef struct {
    char *ip_address;
    int start_port;
    int end_port;
} port_scan_data;

void *port_scanner(void *arg) {
    port_scan_data *data = (port_scan_data *)arg;
    char *ip = data->ip_address;
    int start = data->start_port, end = data->end_port;
    struct sockaddr_in server;
    int sock;

    for (int port = start; port <= end; port++) {
        sock = socket(AF_INET, SOCK_STREAM, 0);
        if (sock < 0) {
            perror("Socket creation failed");
            return NULL;
        }

        server.sin_family = AF_INET;
        server.sin_addr.s_addr = inet_addr(ip);
        server.sin_port = htons(port);

        int connection_result = connect(sock, (struct sockaddr *)&server, sizeof(server));
        if (connection_result == 0) {
            printf("Port %d: OPEN\n", port);
        }
        close(sock);
        usleep(100); // Delay to prevent overwhelming the network
    }
    return NULL;
}

void initiate_scan(char *ip_address) {
    pthread_t threads[THREADS_COUNT];
    port_scan_data thread_data[THREADS_COUNT];
    
    int ports_per_thread = (MAX_PORT - MIN_PORT + 1) / THREADS_COUNT;

    for (int i = 0; i < THREADS_COUNT; i++) {
        thread_data[i].ip_address = ip_address;
        thread_data[i].start_port = MIN_PORT + (i * ports_per_thread);
        thread_data[i].end_port = (i == THREADS_COUNT - 1) ? MAX_PORT : thread_data[i].start_port + ports_per_thread - 1;

        if (pthread_create(&threads[i], NULL, port_scanner, (void *)&thread_data[i]) != 0) {
            perror("Failed to create thread");
            exit(EXIT_FAILURE);
        }
    }

    for (int i = 0; i < THREADS_COUNT; i++) {
        pthread_join(threads[i], NULL);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <IP address>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    printf("Initiating port scan on %s...\n", argv[1]);
    initiate_scan(argv[1]);
    printf("Port scan completed.\n");

    return 0;
}