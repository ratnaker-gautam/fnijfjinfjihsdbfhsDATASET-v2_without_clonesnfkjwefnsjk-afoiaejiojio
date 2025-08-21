//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_THREADS 10

// Struct to hold thread data
struct thread_data {
    int thread_id;
    int target_altitude;
    int current_altitude;
};

// Function to be executed by each thread
void *drone_thread(void *arg) {
    struct thread_data *data = (struct thread_data *) arg;
    int target_altitude = data->target_altitude;
    int current_altitude = data->current_altitude;

    // Simulate drone flight
    while (current_altitude < target_altitude) {
        printf("Thread %d is flying at an altitude of %d meters.\n", data->thread_id, current_altitude);
        current_altitude += 10;
        sleep(1);
    }

    printf("Thread %d has reached its target altitude of %d meters.\n", data->thread_id, target_altitude);

    return NULL;
}

int main() {
    pthread_t threads[MAX_THREADS];
    struct thread_data data[MAX_THREADS];

    // Initialize thread data
    for (int i = 0; i < MAX_THREADS; i++) {
        data[i].thread_id = i + 1;
        data[i].target_altitude = 100 + (i * 50);
        data[i].current_altitude = 0;
    }

    // Create threads
    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_create(&threads[i], NULL, drone_thread, &data[i]);
    }

    // Join threads
    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}