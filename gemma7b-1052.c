//Gemma-7B DATASET v1.0 Category: Fitness Tracker ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>

// Define the fitness tracker structure
typedef struct FitnessTracker {
    int stepsTaken;
    int distanceTraveled;
    int caloriesBurned;
    int heartRate;
} FitnessTracker;

// Create a function to initialize a fitness tracker
void initializeFitnessTracker(FitnessTracker *tracker) {
    tracker->stepsTaken = 0;
    tracker->distanceTraveled = 0;
    tracker->caloriesBurned = 0;
    tracker->heartRate = 0;
}

// Add steps to the tracker
void addSteps(FitnessTracker *tracker, int steps) {
    tracker->stepsTaken += steps;
}

// Add distance to the tracker
void addDistance(FitnessTracker *tracker, int distance) {
    tracker->distanceTraveled += distance;
}

// Add calories burned to the tracker
void addCalories(FitnessTracker *tracker, int calories) {
    tracker->caloriesBurned += calories;
}

// Add heart rate to the tracker
void addHeartRate(FitnessTracker *tracker, int heartRate) {
    tracker->heartRate = heartRate;
}

int main() {
    // Create a fitness tracker
    FitnessTracker tracker;
    initializeFitnessTracker(&tracker);

    // Add some steps, distance, calories burned, and heart rate
    addSteps(&tracker, 1000);
    addDistance(&tracker, 5);
    addCalories(&tracker, 2000);
    addHeartRate(&tracker, 70);

    // Print the fitness tracker data
    printf("Steps taken: %d\n", tracker.stepsTaken);
    printf("Distance traveled: %d miles\n", tracker.distanceTraveled);
    printf("Calories burned: %d\n", tracker.caloriesBurned);
    printf("Heart rate: %d\n", tracker.heartRate);

    return 0;
}