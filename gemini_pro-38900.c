//GEMINI-pro DATASET v1.0 Category: Fitness Tracker ; Style: modular
#include "stdio.h"
#include "stdlib.h"

// Define the structure of a fitness tracker
typedef struct fitness_tracker {
    int steps;
    int distance;
    int calories;
    int active_minutes;
    int sleep_minutes;
} fitness_tracker_t;

// Initialize a fitness tracker
fitness_tracker_t init_fitness_tracker() {
    fitness_tracker_t tracker = {
        .steps = 0,
        .distance = 0,
        .calories = 0,
        .active_minutes = 0,
        .sleep_minutes = 0,
    };
    return tracker;
}

// Update the fitness tracker with new data
void update_fitness_tracker(fitness_tracker_t *tracker, int steps, int distance, int calories, int active_minutes, int sleep_minutes) {
    tracker->steps += steps;
    tracker->distance += distance;
    tracker->calories += calories;
    tracker->active_minutes += active_minutes;
    tracker->sleep_minutes += sleep_minutes;
}

// Print the fitness tracker data
void print_fitness_tracker(fitness_tracker_t tracker) {
    printf("Steps: %d\n", tracker.steps);
    printf("Distance: %d\n", tracker.distance);
    printf("Calories: %d\n", tracker.calories);
    printf("Active minutes: %d\n", tracker.active_minutes);
    printf("Sleep minutes: %d\n", tracker.sleep_minutes);
}

// Main function
int main() {
    // Initialize a fitness tracker
    fitness_tracker_t tracker = init_fitness_tracker();

    // Update the fitness tracker with new data
    update_fitness_tracker(&tracker, 10000, 5000, 2000, 60, 480);

    // Print the fitness tracker data
    printf("\n");
    printf("~~~~~~~~~~~~~~~~~~~~\n");
    printf("Fitness Tracker Data\n");
    printf("~~~~~~~~~~~~~~~~~~~~\n");
    printf("\n");
    print_fitness_tracker(tracker);

    return 0;
}