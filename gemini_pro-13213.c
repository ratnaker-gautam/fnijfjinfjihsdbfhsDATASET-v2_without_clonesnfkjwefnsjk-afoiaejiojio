//GEMINI-pro DATASET v1.0 Category: Fitness Tracker ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

// The fitness tracker data structure
typedef struct {
    int steps;
    int distance;
    int calories;
    int heart_rate;
} fitness_data_t;

// The fitness tracker thread function
void *fitness_tracker_thread(void *arg) {
    // Get the fitness tracker data
    fitness_data_t *data = (fitness_data_t *)arg;

    // Simulate the fitness tracker by generating random data
    srand(time(NULL));
    while (1) {
        sleep(1);

        data->steps += rand() % 10;
        data->distance += rand() % 10;
        data->calories += rand() % 10;
        data->heart_rate += rand() % 10;
    }

    return NULL;
}

// The main function
int main() {
    // Create the fitness tracker data
    fitness_data_t data = {0, 0, 0, 0};

    // Create the fitness tracker thread
    pthread_t thread;
    pthread_create(&thread, NULL, fitness_tracker_thread, &data);

    // Print the fitness tracker data every second
    while (1) {
        sleep(1);

        printf("Steps: %d\n", data.steps);
        printf("Distance: %d\n", data.distance);
        printf("Calories: %d\n", data.calories);
        printf("Heart rate: %d\n", data.heart_rate);
    }

    // Wait for the fitness tracker thread to exit
    pthread_join(thread, NULL);

    return 0;
}