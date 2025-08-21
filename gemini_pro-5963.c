//GEMINI-pro DATASET v1.0 Category: Fitness Tracker ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum number of steps and calories that can be tracked
#define MAX_STEPS 10000
#define MAX_CALORIES 5000

// Define the structure of a fitness tracker entry
typedef struct {
    time_t timestamp;
    int steps;
    int calories;
} FitnessTrackerEntry;

// Create an array of fitness tracker entries
FitnessTrackerEntry entries[MAX_STEPS];

// Initialize the fitness tracker
void initializeFitnessTracker() {
    for (int i = 0; i < MAX_STEPS; i++) {
        entries[i].timestamp = 0;
        entries[i].steps = 0;
        entries[i].calories = 0;
    }
}

// Add a new entry to the fitness tracker
void addFitnessTrackerEntry(time_t timestamp, int steps, int calories) {
    // Find the first empty entry
    int i = 0;
    while (entries[i].timestamp != 0 && i < MAX_STEPS) {
        i++;
    }

    // If there is an empty entry, add the new entry
    if (i < MAX_STEPS) {
        entries[i].timestamp = timestamp;
        entries[i].steps = steps;
        entries[i].calories = calories;
    }
}

// Print the fitness tracker entries
void printFitnessTrackerEntries() {
    for (int i = 0; i < MAX_STEPS; i++) {
        if (entries[i].timestamp != 0) {
            printf("%s, %d steps, %d calories\n", ctime(&entries[i].timestamp), entries[i].steps, entries[i].calories);
        }
    }
}

// Get the total number of steps tracked
int getTotalSteps() {
    int totalSteps = 0;
    for (int i = 0; i < MAX_STEPS; i++) {
        totalSteps += entries[i].steps;
    }
    return totalSteps;
}

// Get the total number of calories tracked
int getTotalCalories() {
    int totalCalories = 0;
    for (int i = 0; i < MAX_STEPS; i++) {
        totalCalories += entries[i].calories;
    }
    return totalCalories;
}

// Main function
int main() {
    // Initialize the fitness tracker
    initializeFitnessTracker();

    // Add some sample entries to the fitness tracker
    addFitnessTrackerEntry(time(NULL), 1000, 200);
    addFitnessTrackerEntry(time(NULL), 2000, 400);
    addFitnessTrackerEntry(time(NULL), 3000, 600);

    // Print the fitness tracker entries
    printFitnessTrackerEntries();

    // Get the total number of steps and calories tracked
    int totalSteps = getTotalSteps();
    int totalCalories = getTotalCalories();

    // Print the total number of steps and calories tracked
    printf("Total steps: %d\n", totalSteps);
    printf("Total calories: %d\n", totalCalories);

    return 0;
}