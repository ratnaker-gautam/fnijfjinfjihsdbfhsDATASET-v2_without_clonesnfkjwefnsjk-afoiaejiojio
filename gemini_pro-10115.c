//GEMINI-pro DATASET v1.0 Category: Fitness Tracker ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Declare the global variables
int steps = 0;
int distance = 0;
int calories = 0;

// Declare the function prototypes
void resetTracker();
void addSteps(int numSteps);
void addDistance(int numDistance);
void addCalories(int numCalories);
void printTracker();

// Define the main function
int main() {
    // Reset the fitness tracker
    resetTracker();

    // Add some steps to the tracker
    addSteps(1000);
    addSteps(2000);
    addSteps(3000);

    // Add some distance to the tracker
    addDistance(1);
    addDistance(2);
    addDistance(3);

    // Add some calories to the tracker
    addCalories(100);
    addCalories(200);
    addCalories(300);

    // Print the fitness tracker
    printTracker();

    // Return 0 to indicate successful execution
    return 0;
}

// Define the resetTracker function
void resetTracker() {
    steps = 0;
    distance = 0;
    calories = 0;
}

// Define the addSteps function
void addSteps(int numSteps) {
    steps += numSteps;
}

// Define the addDistance function
void addDistance(int numDistance) {
    distance += numDistance;
}

// Define the addCalories function
void addCalories(int numCalories) {
    calories += numCalories;
}

// Define the printTracker function
void printTracker() {
    printf("Steps: %d\n", steps);
    printf("Distance: %d\n", distance);
    printf("Calories: %d\n", calories);
}