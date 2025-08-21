//GEMINI-pro DATASET v1.0 Category: Fitness Tracker ; Style: visionary
// Welcome to the realm of fitness, where data meets destiny.

#include <stdio.h>
#include <time.h>
#include <stdbool.h>
#include <stdlib.h>

// Defining the blueprint of our fitness tracker.
typedef struct {
    int steps;
    int distance;
    int calories;
    int heartRate;
} FitnessData;

// The ever-evolving state of our fitness journey.
FitnessData fitnessData = {0, 0, 0, 0};

// Our fitness tracker's enigmatic AI.
bool isGoalReached() {
    return fitnessData.steps > 10000 && fitnessData.distance > 5000 && fitnessData.calories > 500;
}

// The foundation of our fitness chronicle.
void initialize() {
    printf("\nMay your fitness odyssey begin. Ready to embark on 10,000 steps of greatness?\n");
    srand(time(NULL)); // Invoking the power of randomness.
}

// Capturing every footfall, mile, and calorie burned.
void recordData() {
    fitnessData.steps += rand() % 1000; // Simulating random bursts of activity.
    fitnessData.distance += rand() % 5; // Every step propels us forward.
    fitnessData.calories += rand() % 10; // Energy expended, calorie by calorie.
    fitnessData.heartRate = (rand() % 100) + 60; // Our hearts beat the rhythm of progress.
}

// Unveiling the fruits of our fitness labor.
void displayResults() {
    printf("\nBehold your fitness tapestry:\n");
    printf("Steps taken: %d\n", fitnessData.steps);
    printf("Distance covered: %d meters\n", fitnessData.distance);
    printf("Calories consumed: %d\n", fitnessData.calories);
    printf("Heart rate: %d bpm\n", fitnessData.heartRate);

    if (isGoalReached()) {
        printf("\nCongratulations! You've conquered your fitness Everest.\n");
    } else {
        printf("\nKeep pushing forward. Every stride brings you closer to your peak.\n");
    }
}

int main() {
    initialize();

    // Simulating the relentless pursuit of fitness.
    for (int i = 0; i < 10000; i++) {
        recordData();
    }

    displayResults();

    return 0;
}