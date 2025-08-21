//GPT-4o-mini DATASET v1.0 Category: Network Topology Mapper ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_DEVICES 100
#define DEVICE_NAME_LENGTH 20

typedef struct {
    char name[DEVICE_NAME_LENGTH];
    int id;
    int connections[MAX_DEVICES];
    int connection_count;
} Device;

Device devices[MAX_DEVICES];
int device_count = 0;
pthread_mutex_t mutex;

void* discover_connections(void* arg) {
    Device* device = (Device*)arg;
    
    printf("Discovering connections for device: %s (ID: %d)\n", device->name, device->id);
    sleep(1);  // Simulates the delay of network discovery

    // Simulate finding connections
    for (int i = 0; i < device_count; i++) {
        if (i != device->id && rand() % 2) {  // Randomly decide if there's a connection
            pthread_mutex_lock(&mutex);
            device->connections[device->connection_count++] = devices[i].id;
            pthread_mutex_unlock(&mutex);
        }
    }

    return NULL;
}

void print_topology() {
    printf("\nNetwork Topology:\n");
    for (int i = 0; i < device_count; i++) {
        printf("%s (ID: %d) -> ", devices[i].name, devices[i].id);
        for (int j = 0; j < devices[i].connection_count; j++) {
            printf("%s (ID: %d)", devices[devices[i].connections[j]].name, devices[i].connections[j]);
            if (j < devices[i].connection_count - 1) {
                printf(", ");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    pthread_mutex_init(&mutex, NULL);

    // Add devices to the network
    for (int i = 0; i < MAX_DEVICES; i++) {
        snprintf(devices[i].name, DEVICE_NAME_LENGTH, "Device_%d", i);
        devices[i].id = i;
        devices[i].connection_count = 0;
    }

    device_count = MAX_DEVICES;

    pthread_t threads[MAX_DEVICES];

    // Start discovering connections in parallel for each device
    for (int i = 0; i < device_count; i++) {
        if (pthread_create(&threads[i], NULL, discover_connections, (void *)&devices[i]) != 0) {
            fprintf(stderr, "Error creating thread for device %d\n", i);
            exit(1);
        }
    }

    // Wait for all threads to finish
    for (int i = 0; i < device_count; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print the discovered topology
    print_topology();

    pthread_mutex_destroy(&mutex);
    return 0;
}