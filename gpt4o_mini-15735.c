//GPT-4o-mini DATASET v1.0 Category: Network Topology Mapper ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <netinet/ip.h>

#define SUBNET "192.168.1."
#define MAX_DEVICES 256
#define THREAD_COUNT 10

pthread_mutex_t lock;
int active_devices[MAX_DEVICES];
int active_count = 0;

void* ping_device(void* arg) {
    int device_index = *(int*)arg;
    char command[100];
    snprintf(command, sizeof(command), "ping -c 1 -W 1 " SUBNET "%d > /dev/null 2>&1", device_index);

    if (system(command) == 0) {
        pthread_mutex_lock(&lock);
        active_devices[active_count++] = device_index;
        pthread_mutex_unlock(&lock);
    }
    return NULL;
}

void print_active_devices() {
    printf("Active devices found in the subnet %s:\n", SUBNET);
    for (int i = 0; i < active_count; i++) {
        printf(SUBNET "%d\n", active_devices[i]);
    }
}

int main() {
    pthread_t threads[THREAD_COUNT];
    int device_indices[MAX_DEVICES];
    int thread_count = 0;

    // Initialize the mutex
    pthread_mutex_init(&lock, NULL);

    for (int i = 0; i < MAX_DEVICES; i++) {
        device_indices[i] = i; // Store device indices
    }

    // Create threads to ping devices
    for (int i = 0; i < MAX_DEVICES; i++) {
        if (thread_count >= THREAD_COUNT) {
            for (int j = 0; j < THREAD_COUNT; j++) {
                pthread_join(threads[j], NULL);
            }
            thread_count = 0; // Reset thread count
        }

        pthread_create(&threads[thread_count], NULL, ping_device, &device_indices[i]);
        thread_count++;
    }

    // Wait for remaining threads to finish
    for (int i = 0; i < thread_count; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print active devices
    print_active_devices();

    // Clean up the mutex
    pthread_mutex_destroy(&lock);

    return 0;
}