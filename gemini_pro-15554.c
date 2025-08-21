//GEMINI-pro DATASET v1.0 Category: Fitness Tracker ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum number of steps and calories that can be tracked
#define MAX_STEPS 10000
#define MAX_CALORIES 5000

// Define the structure of a fitness tracker entry
typedef struct {
    time_t timestamp;
    int steps;
    int calories;
} fitness_tracker_entry;

// Create an array to store the fitness tracker entries
fitness_tracker_entry entries[MAX_STEPS];

// Initialize the fitness tracker
void init_fitness_tracker() {
    for (int i = 0; i < MAX_STEPS; i++) {
        entries[i].timestamp = 0;
        entries[i].steps = 0;
        entries[i].calories = 0;
    }
}

// Add a new fitness tracker entry
void add_fitness_tracker_entry(time_t timestamp, int steps, int calories) {
    // Check if the array is full
    if (entries[MAX_STEPS - 1].timestamp != 0) {
        printf("Error: The fitness tracker array is full.\n");
        return;
    }

    // Find the first empty entry in the array
    int i;
    for (i = 0; i < MAX_STEPS; i++) {
        if (entries[i].timestamp == 0) {
            break;
        }
    }

    // Add the new entry to the array
    entries[i].timestamp = timestamp;
    entries[i].steps = steps;
    entries[i].calories = calories;
}

// Print the fitness tracker entries
void print_fitness_tracker_entries() {
    printf("Fitness Tracker Entries:\n");
    for (int i = 0; i < MAX_STEPS; i++) {
        if (entries[i].timestamp != 0) {
            printf("%s: %d steps, %d calories\n", ctime(&entries[i].timestamp), entries[i].steps, entries[i].calories);
        }
    }
}

// Calculate the total number of steps and calories tracked
void calculate_totals() {
    int total_steps = 0;
    int total_calories = 0;
    for (int i = 0; i < MAX_STEPS; i++) {
        if (entries[i].timestamp != 0) {
            total_steps += entries[i].steps;
            total_calories += entries[i].calories;
        }
    }

    printf("Total steps: %d\n", total_steps);
    printf("Total calories: %d\n", total_calories);
}

// Main function
int main() {
    // Initialize the fitness tracker
    init_fitness_tracker();

    // Add some sample fitness tracker entries
    add_fitness_tracker_entry(time(NULL), 1000, 200);
    add_fitness_tracker_entry(time(NULL) + 3600, 2000, 300);
    add_fitness_tracker_entry(time(NULL) + 7200, 3000, 400);

    // Print the fitness tracker entries
    print_fitness_tracker_entries();

    // Calculate the total number of steps and calories tracked
    calculate_totals();

    return 0;
}