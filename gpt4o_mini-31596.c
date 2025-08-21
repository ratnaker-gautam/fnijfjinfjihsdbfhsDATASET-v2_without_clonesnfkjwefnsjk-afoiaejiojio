//GPT-4o-mini DATASET v1.0 Category: Network Topology Mapper ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <string.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define MAX_DEVICES 100
#define NUM_THREADS 4
#define BASE_IP "192.168.1."

typedef struct {
    int thread_id;
    char subnet[16];
} thread_data_t;

char *devices[MAX_DEVICES];
int device_count = 0;
pthread_mutex_t lock;

void discover_device(const char *ip) {
    // Simulate network delay
    usleep(rand() % 100000); 

    // Simulated device discovery (in reality, you'd send probes)
    if (rand() % 2 == 0) { // Randomly simulate device found
        pthread_mutex_lock(&lock);
        if (device_count < MAX_DEVICES) {
            devices[device_count] = strdup(ip);
            device_count++;
        }
        pthread_mutex_unlock(&lock);
        printf("Device found: %s\n", ip);
    }
}

void *probe_subnet(void *arg) {
    thread_data_t *data = (thread_data_t *)arg;
    char ip[16];

    for (int i = 1; i < 255; i++) {
        snprintf(ip, sizeof(ip), "%s%d", data->subnet, i);
        discover_device(ip);
    }
    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    thread_data_t thread_data[NUM_THREADS];
    pthread_mutex_init(&lock, NULL);
    srand(time(NULL));

    for (int i = 0; i < NUM_THREADS; i++) {
        snprintf(thread_data[i].subnet, sizeof(thread_data[i].subnet), "%s%d.", BASE_IP, i);
        thread_data[i].thread_id = i;

        if (pthread_create(&threads[i], NULL, probe_subnet, (void *)&thread_data[i]) != 0) {
            fprintf(stderr, "Error creating thread %d\n", i);
            return 1;
        }
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Network Discovery Complete. Devices Found: %d\n", device_count);
    printf("List of Devices:\n");
    for (int i = 0; i < device_count; i++) {
        printf("%s\n", devices[i]);
        free(devices[i]); // Free allocated memory
    }

    pthread_mutex_destroy(&lock);
    return 0;
}