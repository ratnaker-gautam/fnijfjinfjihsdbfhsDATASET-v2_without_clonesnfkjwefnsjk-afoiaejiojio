//Code Llama-13B DATASET v1.0 Category: Fitness Tracker ; Style: ephemeral
// Fitness Tracker

#include <stdio.h>
#include <stdlib.h>

// Define struct for fitness tracker
struct FitnessTracker {
    int steps;
    int calories;
    int distance;
};

// Function to add steps to tracker
void addSteps(struct FitnessTracker *tracker, int steps) {
    tracker->steps += steps;
}

// Function to add calories to tracker
void addCalories(struct FitnessTracker *tracker, int calories) {
    tracker->calories += calories;
}

// Function to add distance to tracker
void addDistance(struct FitnessTracker *tracker, int distance) {
    tracker->distance += distance;
}

// Function to print tracker data
void printTracker(struct FitnessTracker tracker) {
    printf("Steps: %d\n", tracker.steps);
    printf("Calories: %d\n", tracker.calories);
    printf("Distance: %d\n", tracker.distance);
}

int main() {
    // Initialize tracker
    struct FitnessTracker tracker = {0, 0, 0};

    // Add steps to tracker
    addSteps(&tracker, 1000);

    // Add calories to tracker
    addCalories(&tracker, 500);

    // Add distance to tracker
    addDistance(&tracker, 2);

    // Print tracker data
    printTracker(tracker);

    return 0;
}