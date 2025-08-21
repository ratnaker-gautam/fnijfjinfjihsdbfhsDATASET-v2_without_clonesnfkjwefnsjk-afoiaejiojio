//GEMINI-pro DATASET v1.0 Category: Fitness Tracker ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum number of steps that can be recorded
#define MAX_STEPS 1000

// Define the structure of a fitness tracker record
typedef struct fitness_tracker_record {
    time_t timestamp;
    int steps;
} fitness_tracker_record;

// Create an array to store the fitness tracker records
fitness_tracker_record records[MAX_STEPS];

// Initialize the fitness tracker
void initialize_fitness_tracker() {
    // Set the initial number of steps to 0
    for (int i = 0; i < MAX_STEPS; i++) {
        records[i].steps = 0;
    }
}

// Record a step
void record_step() {
    // Get the current time
    time_t timestamp = time(NULL);

    // Find the next available record
    int index = 0;
    while (index < MAX_STEPS && records[index].timestamp != 0) {
        index++;
    }

    // If there is an available record, store the step
    if (index < MAX_STEPS) {
        records[index].timestamp = timestamp;
        records[index].steps = 1;
    }
}

// Get the total number of steps
int get_total_steps() {
    int total_steps = 0;

    // Iterate over the records and count the steps
    for (int i = 0; i < MAX_STEPS; i++) {
        total_steps += records[i].steps;
    }

    return total_steps;
}

// Get the average number of steps per day
float get_average_steps_per_day() {
    // Get the total number of steps
    int total_steps = get_total_steps();

    // Get the current time
    time_t timestamp = time(NULL);

    // Calculate the number of days since the fitness tracker was initialized
    int days = (int) difftime(timestamp, records[0].timestamp) / (60 * 60 * 24);

    // Calculate the average number of steps per day
    float average_steps_per_day = (float) total_steps / days;

    return average_steps_per_day;
}

// Print the fitness tracker data
void print_fitness_tracker_data() {
    // Print the total number of steps
    printf("Total steps: %d\n", get_total_steps());

    // Print the average number of steps per day
    printf("Average steps per day: %.2f\n", get_average_steps_per_day());
}

// Main function
int main() {
    // Initialize the fitness tracker
    initialize_fitness_tracker();

    // Record some steps
    for (int i = 0; i < 100; i++) {
        record_step();
    }

    // Print the fitness tracker data
    print_fitness_tracker_data();

    return 0;
}