//GEMINI-pro DATASET v1.0 Category: Fitness Tracker ; Style: distributed
// Fitness Tracker Example in C
// Distributed Style

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <stdint.h>

// Define the data structures
typedef struct {
    int steps;
    int heart_rate;
    int distance;
    int calories;
} FitnessData;

// Define the thread function
void *fitness_tracker_thread(void *arg) {
    // Get the fitness data
    FitnessData *data = (FitnessData *)arg;

    // Simulate fitness tracking
    while (1) {
        // Generate random fitness data
        data->steps = rand() % 10000;
        data->heart_rate = rand() % 150;
        data->distance = rand() % 100;
        data->calories = rand() % 500;

        // Sleep for a random amount of time
        sleep(rand() % 10);
    }

    return NULL;
}

// Define the main function
int main() {
    // Create a thread to track fitness data
    pthread_t thread;
    FitnessData data;
    pthread_create(&thread, NULL, fitness_tracker_thread, &data);

    // Print the fitness data every second
    while (1) {
        printf("Steps: %d\n", data.steps);
        printf("Heart Rate: %d bpm\n", data.heart_rate);
        printf("Distance: %d meters\n", data.distance);
        printf("Calories: %d kcal\n", data.calories);

        printf("\n");

        sleep(1);
    }

    return 0;
}