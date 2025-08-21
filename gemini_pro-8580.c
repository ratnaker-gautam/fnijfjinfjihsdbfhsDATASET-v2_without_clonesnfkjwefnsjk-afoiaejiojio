//GEMINI-pro DATASET v1.0 Category: Fitness Tracker ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Define the maximum number of steps that can be recorded
#define MAX_STEPS 100000

// Define the structure of a fitness tracker record
typedef struct {
    int steps;
    double distance;
    double calories;
} fitness_record;

// Create an array of fitness tracker records
fitness_record records[MAX_STEPS];

// Initialize the fitness tracker
void init_tracker() {
    for (int i = 0; i < MAX_STEPS; i++) {
        records[i].steps = 0;
        records[i].distance = 0.0;
        records[i].calories = 0.0;
    }
}

// Add a new step to the fitness tracker
void add_step(int steps) {
    if (steps < 0 || steps > MAX_STEPS) {
        printf("Error: Invalid number of steps\n");
        return;
    }

    records[steps].steps++;
    records[steps].distance += 0.0005;  // Assuming each step is 0.5 meters
    records[steps].calories += 0.05;  // Assuming each step burns 5 calories
}

// Print the fitness tracker data
void print_data() {
    printf("Fitness Tracker Data:\n");
    printf("---------------------\n");
    for (int i = 0; i < MAX_STEPS; i++) {
        if (records[i].steps > 0) {
            printf("Step %d:\n", i);
            printf("  Steps: %d\n", records[i].steps);
            printf("  Distance: %.2f meters\n", records[i].distance);
            printf("  Calories: %.2f\n", records[i].calories);
            printf("\n");
        }
    }
}

// Main function
int main() {
    // Initialize the fitness tracker
    init_tracker();

    // Add some steps to the fitness tracker
    add_step(1000);
    add_step(2000);
    add_step(3000);
    add_step(4000);
    add_step(5000);

    // Print the fitness tracker data
    print_data();

    return 0;
}