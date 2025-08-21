//GEMINI-pro DATASET v1.0 Category: Fitness Tracker ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum number of steps that can be recorded
#define MAX_STEPS 10000

// Define the structure of a fitness tracker entry
typedef struct fitness_tracker_entry {
    time_t timestamp;
    int steps;
} fitness_tracker_entry;

// Create an array to store the fitness tracker entries
fitness_tracker_entry entries[MAX_STEPS];

// Initialize the fitness tracker
void init_fitness_tracker() {
    for (int i = 0; i < MAX_STEPS; i++) {
        entries[i].timestamp = 0;
        entries[i].steps = 0;
    }
}

// Add a new entry to the fitness tracker
void add_entry(time_t timestamp, int steps) {
    // Find the first empty entry
    int i = 0;
    while (entries[i].timestamp != 0 && i < MAX_STEPS) {
        i++;
    }

    // If there is an empty entry, add the new entry
    if (i < MAX_STEPS) {
        entries[i].timestamp = timestamp;
        entries[i].steps = steps;
    }
}

// Print the fitness tracker entries
void print_entries() {
    for (int i = 0; i < MAX_STEPS; i++) {
        if (entries[i].timestamp != 0) {
            printf("%ld: %d steps\n", entries[i].timestamp, entries[i].steps);
        }
    }
}

// Get the total number of steps recorded
int get_total_steps() {
    int total_steps = 0;
    for (int i = 0; i < MAX_STEPS; i++) {
        total_steps += entries[i].steps;
    }
    return total_steps;
}

// Get the average number of steps per day
float get_average_steps_per_day() {
    // Get the total number of days
    time_t start_time = entries[0].timestamp;
    time_t end_time = entries[MAX_STEPS - 1].timestamp;
    int days = (end_time - start_time) / (60 * 60 * 24);

    // Get the total number of steps
    int total_steps = get_total_steps();

    // Calculate the average number of steps per day
    float average_steps_per_day = (float)total_steps / days;

    return average_steps_per_day;
}

// Main function
int main() {
    // Initialize the fitness tracker
    init_fitness_tracker();

    // Add some sample entries to the fitness tracker
    add_entry(time(NULL), 1000);
    add_entry(time(NULL), 2000);
    add_entry(time(NULL), 3000);

    // Print the fitness tracker entries
    print_entries();

    // Get the total number of steps recorded
    int total_steps = get_total_steps();
    printf("Total steps: %d\n", total_steps);

    // Get the average number of steps per day
    float average_steps_per_day = get_average_steps_per_day();
    printf("Average steps per day: %.2f\n", average_steps_per_day);

    return 0;
}