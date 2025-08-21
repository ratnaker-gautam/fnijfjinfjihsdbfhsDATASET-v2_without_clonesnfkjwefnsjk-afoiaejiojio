//GEMINI-pro DATASET v1.0 Category: Fitness Tracker ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#include <pthread.h>
#include <unistd.h>

// Fitness tracker data structure
typedef struct {
    int steps;
    int distance;
    int calories;
    time_t timestamp;
} fitness_data_t;

// Thread function to simulate fitness tracking
void *fitness_tracker(void *arg) {
    // Get the fitness data structure
    fitness_data_t *data = (fitness_data_t *)arg;

    // Simulate fitness tracking for 10 seconds
    for (int i = 0; i < 10; i++) {
        // Increment steps, distance, and calories
        data->steps++;
        data->distance += 100;
        data->calories += 50;

        // Update timestamp
        data->timestamp = time(NULL);

        // Sleep for 1 second
        usleep(1000000);
    }

    // Return the fitness data
    return data;
}

// Main function
int main() {
    // Create a fitness data structure
    fitness_data_t data = {0};

    // Create a thread to simulate fitness tracking
    pthread_t thread;
    pthread_create(&thread, NULL, fitness_tracker, &data);

    // Wait for the thread to finish
    pthread_join(thread, NULL);

    // Print the fitness data
    printf("Steps: %d\n", data.steps);
    printf("Distance: %d\n", data.distance);
    printf("Calories: %d\n", data.calories);
    printf("Timestamp: %s", ctime(&data.timestamp));

    return 0;
}