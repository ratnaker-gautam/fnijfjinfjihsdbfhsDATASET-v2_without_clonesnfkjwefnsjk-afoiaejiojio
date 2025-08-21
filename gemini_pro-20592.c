//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_LIGHTS 4
#define GREEN 0
#define YELLOW 1
#define RED 2

// Define the shared data structure and mutex
struct TrafficLight {
    int state;
    pthread_mutex_t mutex;
};

struct TrafficLight lights[NUM_LIGHTS];

// Define the thread function
void *light_thread(void *arg) {
    int id = (int) arg;
    int next_state = (id + 1) % NUM_LIGHTS;

    while (true) {
        // Acquire the mutex
        pthread_mutex_lock(&lights[id].mutex);

        // Change the light state
        lights[id].state = GREEN;

        // Sleep for the green light duration
        sleep(5);

        // Change the light state
        lights[id].state = YELLOW;

        // Sleep for the yellow light duration
        sleep(1);

        // Change the light state
        lights[id].state = RED;

        // Release the mutex
        pthread_mutex_unlock(&lights[id].mutex);

        // Sleep for the red light duration
        sleep(5);
    }

    return NULL;
}

int main() {
    // Initialize the shared data structure
    for (int i = 0; i < NUM_LIGHTS; i++) {
        lights[i].state = RED;
        pthread_mutex_init(&lights[i].mutex, NULL);
    }

    // Create the threads
    pthread_t threads[NUM_LIGHTS];
    for (int i = 0; i < NUM_LIGHTS; i++) {
        pthread_create(&threads[i], NULL, light_thread, (void *) i);
    }

    // Join the threads
    for (int i = 0; i < NUM_LIGHTS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}