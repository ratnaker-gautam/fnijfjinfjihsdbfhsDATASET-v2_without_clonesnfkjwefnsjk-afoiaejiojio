//Code Llama-13B DATASET v1.0 Category: Fitness Tracker ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Global variables
int total_steps = 0;
int daily_steps = 0;
int total_calories = 0;
int daily_calories = 0;
int total_distance = 0;
int daily_distance = 0;

// Function to update the daily steps
void update_daily_steps(int steps) {
    daily_steps += steps;
    total_steps += steps;
}

// Function to update the daily calories
void update_daily_calories(int calories) {
    daily_calories += calories;
    total_calories += calories;
}

// Function to update the daily distance
void update_daily_distance(int distance) {
    daily_distance += distance;
    total_distance += distance;
}

// Function to display the current status
void display_status() {
    printf("Total steps: %d\n", total_steps);
    printf("Daily steps: %d\n", daily_steps);
    printf("Total calories: %d\n", total_calories);
    printf("Daily calories: %d\n", daily_calories);
    printf("Total distance: %d\n", total_distance);
    printf("Daily distance: %d\n", daily_distance);
}

// Main function
int main() {
    // Initialize the daily steps, calories, and distance to 0
    daily_steps = 0;
    daily_calories = 0;
    daily_distance = 0;

    // Loop for 10 days
    for (int i = 0; i < 10; i++) {
        // Generate random steps, calories, and distance
        int steps = rand() % 10000;
        int calories = rand() % 10000;
        int distance = rand() % 10000;

        // Update the daily steps, calories, and distance
        update_daily_steps(steps);
        update_daily_calories(calories);
        update_daily_distance(distance);

        // Display the current status
        display_status();
    }

    return 0;
}