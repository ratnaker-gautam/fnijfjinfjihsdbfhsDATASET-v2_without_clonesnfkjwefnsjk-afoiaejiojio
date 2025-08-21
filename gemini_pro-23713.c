//GEMINI-pro DATASET v1.0 Category: Fitness Tracker ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum number of steps per day
#define MAX_STEPS 10000

// Define the structure of a fitness tracker entry
typedef struct {
    time_t timestamp;
    int steps;
} fitness_tracker_entry;

// Create an array of fitness tracker entries
fitness_tracker_entry entries[MAX_STEPS];

// Initialize the fitness tracker
void init_fitness_tracker() {
    for (int i = 0; i < MAX_STEPS; i++) {
        entries[i].timestamp = 0;
        entries[i].steps = 0;
    }
}

// Add a new step to the fitness tracker
void add_step(time_t timestamp) {
    // Find the first empty entry in the array
    int i;
    for (i = 0; i < MAX_STEPS; i++) {
        if (entries[i].timestamp == 0) {
            break;
        }
    }

    // If the array is full, return an error
    if (i == MAX_STEPS) {
        fprintf(stderr, "Error: fitness tracker is full\n");
        return;
    }

    // Add the new step to the array
    entries[i].timestamp = timestamp;
    entries[i].steps++;
}

// Get the total number of steps taken today
int get_total_steps() {
    int total_steps = 0;

    // Iterate over the array of fitness tracker entries
    for (int i = 0; i < MAX_STEPS; i++) {
        // If the entry is empty, skip it
        if (entries[i].timestamp == 0) {
            continue;
        }

        // Add the number of steps in the entry to the total
        total_steps += entries[i].steps;
    }

    return total_steps;
}

// Print the fitness tracker entries
void print_fitness_tracker() {
    // Iterate over the array of fitness tracker entries
    for (int i = 0; i < MAX_STEPS; i++) {
        // If the entry is empty, skip it
        if (entries[i].timestamp == 0) {
            continue;
        }

        // Print the entry
        printf("%s %d\n", ctime(&entries[i].timestamp), entries[i].steps);
    }
}

// Main function
int main() {
    // Initialize the fitness tracker
    init_fitness_tracker();

    // Add some steps to the fitness tracker
    add_step(time(NULL));
    add_step(time(NULL) + 60);
    add_step(time(NULL) + 120);

    // Get the total number of steps taken today
    int total_steps = get_total_steps();

    // Print the fitness tracker entries
    print_fitness_tracker();

    return 0;
}