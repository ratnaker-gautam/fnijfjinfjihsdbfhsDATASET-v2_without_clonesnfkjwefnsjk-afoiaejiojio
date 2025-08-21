//GEMINI-pro DATASET v1.0 Category: Fitness Tracker ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of steps that can be stored
#define MAX_STEPS 1000

// Define the structure of a step
typedef struct {
    int timestamp;
    int count;
} Step;

// Create an array of steps
Step steps[MAX_STEPS];

// Create a variable to store the current index of the step array
int current_index = 0;

// Create a variable to store the total number of steps taken
int total_steps = 0;

// Function to add a step to the array
void add_step(int timestamp, int count) {
    // Check if the array is full
    if (current_index == MAX_STEPS) {
        printf("Error: The step array is full.\n");
        return;
    }

    // Add the step to the array
    steps[current_index].timestamp = timestamp;
    steps[current_index].count = count;

    // Increment the current index
    current_index++;

    // Increment the total number of steps taken
    total_steps += count;
}

// Function to print the steps in the array
void print_steps() {
    // Loop through the array of steps
    for (int i = 0; i < current_index; i++) {
        // Print the timestamp and count of each step
        printf("Timestamp: %d, Count: %d\n", steps[i].timestamp, steps[i].count);
    }
}

// Function to get the total number of steps taken
int get_total_steps() {
    // Return the total number of steps taken
    return total_steps;
}

// Function to get the average number of steps taken per day
float get_average_steps_per_day() {
    // Get the current time
    time_t now = time(NULL);

    // Get the number of days since the first step was taken
    int days = (now - steps[0].timestamp) / 86400;

    // Calculate the average number of steps taken per day
    float average_steps_per_day = (float)total_steps / days;

    // Return the average number of steps taken per day
    return average_steps_per_day;
}

// Main function
int main() {
    // Add some steps to the array
    add_step(1596988800, 1000);
    add_step(1596992400, 2000);
    add_step(1597078800, 3000);
    add_step(1597165200, 4000);
    add_step(1597251600, 5000);

    // Print the steps in the array
    printf("Steps taken:\n");
    print_steps();

    // Get the total number of steps taken
    int total_steps = get_total_steps();

    // Print the total number of steps taken
    printf("Total steps taken: %d\n", total_steps);

    // Get the average number of steps taken per day
    float average_steps_per_day = get_average_steps_per_day();

    // Print the average number of steps taken per day
    printf("Average steps taken per day: %.2f\n", average_steps_per_day);

    return 0;
}