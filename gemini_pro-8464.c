//GEMINI-pro DATASET v1.0 Category: Fitness Tracker ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define the maximum number of steps that can be recorded
#define MAX_STEPS 1000000

// Define the maximum number of activities that can be recorded
#define MAX_ACTIVITIES 100

// Define the structure of a step
typedef struct step {
    int timestamp;
    int count;
} step;

// Define the structure of an activity
typedef struct activity {
    char *name;
    int start_time;
    int end_time;
    int steps;
} activity;

// Create an array to store the steps
step steps[MAX_STEPS];

// Create an array to store the activities
activity activities[MAX_ACTIVITIES];

// Create a variable to store the current number of steps
int num_steps = 0;

// Create a variable to store the current number of activities
int num_activities = 0;

// Create a variable to store the total number of steps taken
int total_steps = 0;

// Create a variable to store the total number of calories burned
int total_calories = 0;

// Create a function to add a new step to the array
void add_step(int timestamp, int count) {
    // Check if the array is full
    if (num_steps == MAX_STEPS) {
        printf("Error: The array is full.\n");
        return;
    }

    // Add the new step to the array
    steps[num_steps].timestamp = timestamp;
    steps[num_steps].count = count;

    // Increment the number of steps
    num_steps++;
}

// Create a function to add a new activity to the array
void add_activity(char *name, int start_time, int end_time, int steps) {
    // Check if the array is full
    if (num_activities == MAX_ACTIVITIES) {
        printf("Error: The array is full.\n");
        return;
    }

    // Add the new activity to the array
    activities[num_activities].name = strdup(name);
    activities[num_activities].start_time = start_time;
    activities[num_activities].end_time = end_time;
    activities[num_activities].steps = steps;

    // Increment the number of activities
    num_activities++;
}

// Create a function to calculate the total number of steps taken
int calculate_total_steps() {
    // Initialize the total number of steps to 0
    total_steps = 0;

    // Loop through the array of steps
    for (int i = 0; i < num_steps; i++) {
        // Add the number of steps in the current step to the total number of steps
        total_steps += steps[i].count;
    }

    // Return the total number of steps
    return total_steps;
}

// Create a function to calculate the total number of calories burned
int calculate_total_calories() {
    // Initialize the total number of calories burned to 0
    total_calories = 0;

    // Loop through the array of activities
    for (int i = 0; i < num_activities; i++) {
        // Calculate the number of calories burned during the current activity
        int calories_burned = (activities[i].steps * 0.05) + 50;

        // Add the number of calories burned during the current activity to the total number of calories burned
        total_calories += calories_burned;
    }

    // Return the total number of calories burned
    return total_calories;
}

// Create a function to print the fitness tracker data
void print_fitness_tracker_data() {
    // Print the total number of steps taken
    printf("Total steps taken: %d\n", total_steps);

    // Print the total number of calories burned
    printf("Total calories burned: %d\n", total_calories);

    // Print the list of activities
    printf("Activities:\n");
    for (int i = 0; i < num_activities; i++) {
        printf("  * %s: %d steps, %d calories burned\n", activities[i].name, activities[i].steps, (activities[i].steps * 0.05) + 50);
    }
}

// Create a main function
int main() {
    // Initialize the fitness tracker
    srand(time(NULL));
    for (int i = 0; i < 1000; i++) {
        add_step(i, rand() % 100);
    }
    add_activity("Walking", 0, 60 * 60, 5000);
    add_activity("Running", 60 * 60, 90 * 60, 3000);
    add_activity("Cycling", 90 * 60, 120 * 60, 2000);

    // Calculate the total number of steps taken
    total_steps = calculate_total_steps();

    // Calculate the total number of calories burned
    total_calories = calculate_total_calories();

    // Print the fitness tracker data
    print_fitness_tracker_data();

    return 0;
}