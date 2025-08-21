//GPT-4o-mini DATASET v1.0 Category: Port Scanner ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>
#include <time.h>

#define MAX_THREADS 10
#define PORT_RANGE 100
#define TARGET_IP "127.0.0.1"

typedef struct {
    int port;
    int *results;
} thread_data_t;

void *scan_port(void *arg) {
    thread_data_t *data = (thread_data_t *)arg;
    int sock;
    struct sockaddr_in server;
    int result;

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        pthread_exit(NULL);
    }

    server.sin_family = AF_INET;
    server.sin_port = htons(data->port);
    server.sin_addr.s_addr = inet_addr(TARGET_IP);

    result = connect(sock, (struct sockaddr *)&server, sizeof(server));
    if (result == 0) {
        printf("Port %d is open\n", data->port);
        data->results[data->port] = 1;
    } else {
        data->results[data->port] = 0;
    }

    close(sock);
    pthread_exit(NULL);
}

void print_results(int *results, int port_range) {
    printf("\nPort scan results:\n");
    for (int i = 1; i <= port_range; i++) {
        if (results[i]) {
            printf("Port %d: OPEN\n", i);
        } else {
            printf("Port %d: CLOSED\n", i);
        }
    }
}

int main() {
    pthread_t threads[MAX_THREADS];
    thread_data_t thread_data[MAX_THREADS];
    int results[PORT_RANGE + 1] = {0};
    int thread_count = 0;

    printf("Starting port scan on %s...\n", TARGET_IP);
    
    time_t start_time = time(NULL);
    
    for (int port = 1; port <= PORT_RANGE; port++) {
        thread_data[thread_count].port = port;
        thread_data[thread_count].results = results;

        if (pthread_create(&threads[thread_count], NULL, scan_port, &thread_data[thread_count]) != 0) {
            fprintf(stderr, "Failed to create thread for port %d\n", port);
        }

        thread_count++;
        
        // Join threads if we reach max thread count
        if (thread_count == MAX_THREADS) {
            for (int i = 0; i < MAX_THREADS; i++) {
                pthread_join(threads[i], NULL);
            }
            thread_count = 0;  // Reset the thread count for next batch
        }
    }

    // Join any remaining threads
    for (int i = 0; i < thread_count; i++) {
        pthread_join(threads[i], NULL);
    }

    time_t end_time = time(NULL);
    printf("Scan completed in %ld seconds.\n", end_time - start_time);

    print_results(results, PORT_RANGE);
    return 0;
}