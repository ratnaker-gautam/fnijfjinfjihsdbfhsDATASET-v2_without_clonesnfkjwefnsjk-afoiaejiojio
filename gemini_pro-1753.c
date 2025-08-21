//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 4

typedef struct {
    int tid;
    int num_iterations;
    float temperature;
    float humidity;
} thread_args;

void *weather_simulation(void *args) {
    thread_args *targs = (thread_args *)args;

    for (int i = 0; i < targs->num_iterations; i++) {
        // Simulate weather conditions
        targs->temperature += (rand() % 10) / 10.0;
        targs->humidity += (rand() % 10) / 100.0;

        // Print weather conditions
        printf("Thread %d: Temperature: %.1f, Humidity: %.2f\n", targs->tid, targs->temperature, targs->humidity);
    }

    return NULL;
}

int main() {
    // Initialize thread arguments
    thread_args targs[NUM_THREADS];
    for (int i = 0; i < NUM_THREADS; i++) {
        targs[i].tid = i;
        targs[i].num_iterations = 100;
        targs[i].temperature = 20.0;
        targs[i].humidity = 50.0;
    }

    // Create threads
    pthread_t threads[NUM_THREADS];
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, weather_simulation, &targs[i]);
    }

    // Join threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}