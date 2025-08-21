//GEMINI-pro DATASET v1.0 Category: Fitness Tracker ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>

// Structure to hold fitness data
typedef struct fitness_data {
    int steps;
    int calories;
    int active_minutes;
    int sleep_duration;
} fitness_data_t;

// Function to print fitness data
void print_fitness_data(fitness_data_t *data) {
    printf("Steps: %d\n", data->steps);
    printf("Calories: %d\n", data->calories);
    printf("Active minutes: %d\n", data->active_minutes);
    printf("Sleep duration: %d\n", data->sleep_duration);
}

// Function to track steps
int track_steps() {
    // Simulate step tracking
    return rand() % 10000;
}

// Function to track calories
int track_calories() {
    // Simulate calorie tracking
    return rand() % 500;
}

// Function to track active minutes
int track_active_minutes() {
    // Simulate active minute tracking
    return rand() % 60;
}

// Function to track sleep duration
int track_sleep_duration() {
    // Simulate sleep duration tracking
    return rand() % 480;
}

// Main function
int main() {
    // Create a fitness tracker
    fitness_data_t tracker;

    // Initialize fitness data
    tracker.steps = 0;
    tracker.calories = 0;
    tracker.active_minutes = 0;
    tracker.sleep_duration = 0;

    // Track fitness data for a day
    for (int i = 0; i < 24; i++) {
        // Track steps
        tracker.steps += track_steps();

        // Track calories
        tracker.calories += track_calories();

        // Track active minutes
        tracker.active_minutes += track_active_minutes();

        // Track sleep duration
        if (i >= 22) {
            tracker.sleep_duration += track_sleep_duration();
        }
    }

    // Print fitness data
    print_fitness_data(&tracker);

    return 0;
}