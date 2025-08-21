//GEMINI-pro DATASET v1.0 Category: Fitness Tracker ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Define thread parameters
typedef struct {
    int id;
    int steps;
    int calories;
} fitness_data;

// Shared data between threads
int total_steps = 0;
int total_calories = 0;

// Mutex to protect shared data
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Thread function to simulate fitness tracker
void *fitness_tracker(void *args) {
    fitness_data *data = (fitness_data *)args;

    // Randomly generate steps and calories for this thread
    int steps = rand() % 10000;
    int calories = rand() % 1000;

    // Update thread-local data
    data->steps = steps;
    data->calories = calories;

    // Update shared data
    pthread_mutex_lock(&mutex);
    total_steps += steps;
    total_calories += calories;
    pthread_mutex_unlock(&mutex);

    pthread_exit(NULL);
}

int main() {
    // Create threads
    const int num_threads = 10;
    pthread_t threads[num_threads];

    fitness_data data[num_threads];
    for (int i = 0; i < num_threads; i++) {
        data[i].id = i;
        pthread_create(&threads[i], NULL, fitness_tracker, &data[i]);
    }

    // Join threads
    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print results
    printf("Total steps: %d\n", total_steps);
    printf("Total calories: %d\n", total_calories);

    return 0;
}