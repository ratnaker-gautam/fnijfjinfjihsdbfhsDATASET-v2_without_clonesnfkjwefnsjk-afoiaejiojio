//GEMINI-pro DATASET v1.0 Category: Fitness Tracker ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Define the fitness tracker data structure
typedef struct {
    int steps;
    int calories;
    int distance;
} fitness_tracker_data;

// Define the fitness tracker thread
typedef struct {
    pthread_t thread;
    fitness_tracker_data data;
} fitness_tracker_thread;

// Define the fitness tracker thread function
void *fitness_tracker_thread_function(void *arg) {
    fitness_tracker_thread *thread = (fitness_tracker_thread *)arg;

    // Initialize the fitness tracker data
    thread->data.steps = 0;
    thread->data.calories = 0;
    thread->data.distance = 0;

    while (1) {
        // Sleep for 1 second
        sleep(1);

        // Update the fitness tracker data
        thread->data.steps++;
        thread->data.calories++;
        thread->data.distance++;
    }

    return NULL;
}

// Define the fitness tracker main function
int main(int argc, char *argv[]) {
    // Create the fitness tracker thread
    fitness_tracker_thread thread;
    pthread_create(&thread.thread, NULL, fitness_tracker_thread_function, &thread);

    // Wait for the fitness tracker thread to finish
    pthread_join(thread.thread, NULL);

    // Print the fitness tracker data
    printf("Steps: %d\n", thread.data.steps);
    printf("Calories: %d\n", thread.data.calories);
    printf("Distance: %d\n", thread.data.distance);

    return 0;
}