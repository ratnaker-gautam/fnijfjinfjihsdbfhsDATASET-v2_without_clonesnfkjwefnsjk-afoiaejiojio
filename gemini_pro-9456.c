//GEMINI-pro DATASET v1.0 Category: Fitness Tracker ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum number of steps to keep track of
#define MAX_STEPS 1000

// Define the types of activities that can be tracked
typedef enum {
    WALKING,
    RUNNING,
    CYCLING,
    SWIMMING
} activity_type;

// Define the structure of a step
typedef struct {
    time_t timestamp;
    activity_type activity;
    int num_steps;
} step;

// Create an array to store the steps
step steps[MAX_STEPS];

// Initialize the fitness tracker
void init_fitness_tracker() {
    // Set all of the steps to zero
    for (int i = 0; i < MAX_STEPS; i++) {
        steps[i].timestamp = 0;
        steps[i].activity = WALKING;
        steps[i].num_steps = 0;
    }
}

// Add a step to the fitness tracker
void add_step(time_t timestamp, activity_type activity, int num_steps) {
    // Find the first empty slot in the array
    int i;
    for (i = 0; i < MAX_STEPS; i++) {
        if (steps[i].timestamp == 0) {
            break;
        }
    }

    // If there are no empty slots, then overwrite the oldest step
    if (i == MAX_STEPS) {
        i = 0;
    }

    // Add the step to the array
    steps[i].timestamp = timestamp;
    steps[i].activity = activity;
    steps[i].num_steps += num_steps;
}

// Print the steps to the console
void print_steps() {
    // Print the header
    printf("Timestamp\tActivity\tNum Steps\n");

    // Print each step
    for (int i = 0; i < MAX_STEPS; i++) {
        if (steps[i].timestamp != 0) {
            printf("%s\t", ctime(&steps[i].timestamp));
            switch (steps[i].activity) {
                case WALKING:
                    printf("Walking\t");
                    break;
                case RUNNING:
                    printf("Running\t");
                    break;
                case CYCLING:
                    printf("Cycling\t");
                    break;
                case SWIMMING:
                    printf("Swimming\t");
                    break;
            }
            printf("%d\n", steps[i].num_steps);
        }
    }
}

// Get the total number of steps taken
int get_total_steps() {
    int total_steps = 0;

    // Loop through all of the steps
    for (int i = 0; i < MAX_STEPS; i++) {
        // Add the number of steps to the total
        total_steps += steps[i].num_steps;
    }

    // Return the total number of steps
    return total_steps;
}

// Get the average number of steps taken per day
float get_average_steps_per_day() {
    // Get the total number of steps taken
    int total_steps = get_total_steps();

    // Get the number of days that have been tracked
    int num_days = 0;
    for (int i = 0; i < MAX_STEPS; i++) {
        if (steps[i].timestamp != 0) {
            num_days++;
        }
    }

    // Calculate the average number of steps per day
    float average_steps_per_day = (float) total_steps / num_days;

    // Return the average number of steps per day
    return average_steps_per_day;
}

// Main function
int main() {
    // Initialize the fitness tracker
    init_fitness_tracker();

    // Add some steps to the fitness tracker
    add_step(time(NULL), WALKING, 1000);
    add_step(time(NULL), RUNNING, 2000);
    add_step(time(NULL), CYCLING, 3000);
    add_step(time(NULL), SWIMMING, 4000);

    // Print the steps to the console
    print_steps();

    // Get the total number of steps taken
    int total_steps = get_total_steps();

    // Get the average number of steps taken per day
    float average_steps_per_day = get_average_steps_per_day();

    // Print the total number of steps taken and the average number of steps taken per day
    printf("Total steps taken: %d\n", total_steps);
    printf("Average steps taken per day: %.2f\n", average_steps_per_day);

    return 0;
}