//GPT-4o-mini DATASET v1.0 Category: Network Ping Test ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <pthread.h>
#include <time.h>

#define MAX_THREADS 10
#define PING_COUNT 4
#define BUFFER_SIZE 64

typedef struct {
    char *ip_address;
    int thread_id;
} ping_data;

void *ping_host(void *arg) {
    ping_data *data = (ping_data *)arg;
    char command[100];
    char result[BUFFER_SIZE];
    int status;

    for (int i = 0; i < PING_COUNT; i++) {
        snprintf(command, sizeof(command), "ping -c 1 %s", data->ip_address);
        FILE *fp = popen(command, "r");
        if (fp == NULL) {
            fprintf(stderr, "Error executing ping command for %s in thread %d\n", data->ip_address, data->thread_id);
            pthread_exit(NULL);
        }

        while (fgets(result, sizeof(result), fp) != NULL) {
            printf("Thread %d: %s", data->thread_id, result);
        }

        status = pclose(fp);
        if (status == -1) {
            fprintf(stderr, "Error closing stream for %s in thread %d\n", data->ip_address, data->thread_id);
        }

        sleep(1);
    }
    pthread_exit(NULL);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <ip_address1> <ip_address2> ... <ip_addressN>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    pthread_t threads[MAX_THREADS];
    ping_data data[MAX_THREADS];
    int num_ips = argc - 1;
    int thread_count = (num_ips < MAX_THREADS) ? num_ips : MAX_THREADS;

    for (int i = 0; i < thread_count; i++) {
        data[i].ip_address = argv[i + 1];
        data[i].thread_id = i;
        if (pthread_create(&threads[i], NULL, ping_host, (void *)&data[i]) != 0) {
            fprintf(stderr, "Error creating thread for %s\n", data[i].ip_address);
            exit(EXIT_FAILURE);
        }
    }

    for (int i = 0; i < thread_count; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("All ping tests completed.\n");
    return 0;
}