//GEMINI-pro DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: synchronous
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <pthread.h>
#include <unistd.h>

// Baggage handling system state
typedef struct {
    // Number of bags currently in the system
    int num_bags;
    // Capacity of the baggage handling system
    int capacity;
    // Condition variable for baggage handlers
    pthread_cond_t baggage_handlers_cv;
    // Condition variable for baggage loaders
    pthread_cond_t baggage_loaders_cv;
    // Mutex for accessing the baggage handling system state
    pthread_mutex_t mutex;
} baggage_handling_system_state;

// Baggage handler thread function
void *baggage_handler(void *arg) {
    baggage_handling_system_state *state = (baggage_handling_system_state *)arg;

    while (true) {
        // Acquire the mutex
        pthread_mutex_lock(&state->mutex);

        // Wait for there to be at least one bag in the system
        while (state->num_bags == 0) {
            pthread_cond_wait(&state->baggage_handlers_cv, &state->mutex);
        }

        // Remove a bag from the system
        state->num_bags--;

        // Signal to the baggage loaders that there is a bag available
        pthread_cond_signal(&state->baggage_loaders_cv);

        // Release the mutex
        pthread_mutex_unlock(&state->mutex);
    }

    return NULL;
}

// Baggage loader thread function
void *baggage_loader(void *arg) {
    baggage_handling_system_state *state = (baggage_handling_system_state *)arg;

    while (true) {
        // Acquire the mutex
        pthread_mutex_lock(&state->mutex);

        // Wait for there to be a bag available
        while (state->num_bags == state->capacity) {
            pthread_cond_wait(&state->baggage_loaders_cv, &state->mutex);
        }

        // Add a bag to the system
        state->num_bags++;

        // Signal to the baggage handlers that there is a bag in the system
        pthread_cond_signal(&state->baggage_handlers_cv);

        // Release the mutex
        pthread_mutex_unlock(&state->mutex);
    }

    return NULL;
}

int main() {
    // Initialize the baggage handling system state
    baggage_handling_system_state state;
    state.num_bags = 0;
    state.capacity = 10;
    pthread_cond_init(&state.baggage_handlers_cv, NULL);
    pthread_cond_init(&state.baggage_loaders_cv, NULL);
    pthread_mutex_init(&state.mutex, NULL);

    // Create the baggage handler and baggage loader threads
    pthread_t baggage_handler_threads[5];
    pthread_t baggage_loader_threads[5];
    for (int i = 0; i < 5; i++) {
        pthread_create(&baggage_handler_threads[i], NULL, baggage_handler, &state);
        pthread_create(&baggage_loader_threads[i], NULL, baggage_loader, &state);
    }

    // Simulate the arrival and departure of bags
    while (true) {
        // Randomly generate a number of bags to arrive
        int num_arriving_bags = rand() % 10;

        // Acquire the mutex
        pthread_mutex_lock(&state.mutex);

        // Add the arriving bags to the system
        state.num_bags += num_arriving_bags;

        // Signal to the baggage handlers that there are bags in the system
        pthread_cond_broadcast(&state.baggage_handlers_cv);

        // Release the mutex
        pthread_mutex_unlock(&state.mutex);

        // Randomly generate a number of bags to depart
        int num_departing_bags = rand() % 10;

        // Acquire the mutex
        pthread_mutex_lock(&state.mutex);

        // Remove the departing bags from the system
        state.num_bags -= num_departing_bags;

        // Signal to the baggage loaders that there are bags available
        pthread_cond_broadcast(&state.baggage_loaders_cv);

        // Release the mutex
        pthread_mutex_unlock(&state.mutex);

        // Sleep for a random amount of time
        usleep(rand() % 1000000);
    }

    // Join the baggage handler and baggage loader threads
    for (int i = 0; i < 5; i++) {
        pthread_join(baggage_handler_threads[i], NULL);
        pthread_join(baggage_loader_threads[i], NULL);
    }

    // Destroy the condition variables and mutex
    pthread_cond_destroy(&state.baggage_handlers_cv);
    pthread_cond_destroy(&state.baggage_loaders_cv);
    pthread_mutex_destroy(&state.mutex);

    return 0;
}