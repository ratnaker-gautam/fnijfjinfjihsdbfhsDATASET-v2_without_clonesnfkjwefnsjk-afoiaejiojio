//GEMINI-pro DATASET v1.0 Category: Fitness Tracker ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum number of steps that can be recorded
#define MAX_STEPS 10000

// Define the maximum number of calories that can be burned
#define MAX_CALORIES 1000

// Define the maximum number of minutes that can be exercised
#define MAX_MINUTES 60

// Define the structure of a fitness tracker entry
typedef struct fitness_tracker_entry {
    time_t timestamp;
    int steps;
    int calories;
    int minutes;
} fitness_tracker_entry;

// Create an array of fitness tracker entries
fitness_tracker_entry entries[MAX_STEPS];

// Initialize the fitness tracker
void init_fitness_tracker() {
    for (int i = 0; i < MAX_STEPS; i++) {
        entries[i].timestamp = 0;
        entries[i].steps = 0;
        entries[i].calories = 0;
        entries[i].minutes = 0;
    }
}

// Add an entry to the fitness tracker
void add_entry(time_t timestamp, int steps, int calories, int minutes) {
    // Find the first empty entry in the array
    int i = 0;
    while (entries[i].timestamp != 0) {
        i++;
    }

    // Add the entry to the array
    entries[i].timestamp = timestamp;
    entries[i].steps = steps;
    entries[i].calories = calories;
    entries[i].minutes = minutes;
}

// Print the fitness tracker entries
void print_entries() {
    for (int i = 0; i < MAX_STEPS; i++) {
        if (entries[i].timestamp != 0) {
            printf("%ld, %d, %d, %d\n", entries[i].timestamp, entries[i].steps, entries[i].calories, entries[i].minutes);
        }
    }
}

// Get the total number of steps taken
int get_total_steps() {
    int total_steps = 0;
    for (int i = 0; i < MAX_STEPS; i++) {
        total_steps += entries[i].steps;
    }
    return total_steps;
}

// Get the total number of calories burned
int get_total_calories() {
    int total_calories = 0;
    for (int i = 0; i < MAX_STEPS; i++) {
        total_calories += entries[i].calories;
    }
    return total_calories;
}

// Get the total number of minutes exercised
int get_total_minutes() {
    int total_minutes = 0;
    for (int i = 0; i < MAX_STEPS; i++) {
        total_minutes += entries[i].minutes;
    }
    return total_minutes;
}

// Main function
int main() {
    // Initialize the fitness tracker
    init_fitness_tracker();

    // Add some entries to the fitness tracker
    add_entry(time(NULL), 1000, 100, 30);
    add_entry(time(NULL), 2000, 200, 60);
    add_entry(time(NULL), 3000, 300, 90);

    // Print the fitness tracker entries
    print_entries();

    // Get the total number of steps taken
    int total_steps = get_total_steps();

    // Get the total number of calories burned
    int total_calories = get_total_calories();

    // Get the total number of minutes exercised
    int total_minutes = get_total_minutes();

    // Print the total number of steps taken, calories burned, and minutes exercised
    printf("Total steps: %d\n", total_steps);
    printf("Total calories: %d\n", total_calories);
    printf("Total minutes: %d\n", total_minutes);

    return 0;
}