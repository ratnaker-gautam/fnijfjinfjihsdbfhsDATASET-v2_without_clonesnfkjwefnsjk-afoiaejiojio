//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Define the maximum number of workouts that can be tracked
#define MAX_WORKOUTS 100

// Define the structure for a single workout
typedef struct {
    int duration; // in seconds
    int caloriesBurned;
} Workout;

// Define the structure for the fitness tracker
typedef struct {
    int numWorkouts;
    Workout workouts[MAX_WORKOUTS];
} FitnessTracker;

// Function to initialize the fitness tracker
void initFitnessTracker(FitnessTracker* tracker) {
    tracker->numWorkouts = 0;
}

// Function to add a workout to the fitness tracker
void addWorkout(FitnessTracker* tracker, int duration, int caloriesBurned) {
    if (tracker->numWorkouts >= MAX_WORKOUTS) {
        printf("Error: Maximum number of workouts reached.\n");
        return;
    }

    tracker->workouts[tracker->numWorkouts] = (Workout){
       .duration = duration,
       .caloriesBurned = caloriesBurned
    };

    tracker->numWorkouts++;
}

// Function to display the summary of all workouts in the fitness tracker
void displaySummary(FitnessTracker* tracker) {
    printf("Total Workouts: %d\n", tracker->numWorkouts);
    printf("Total Duration: %d seconds\n", 0);
    printf("Total Calories Burned: %d\n", 0);

    for (int i = 0; i < tracker->numWorkouts; i++) {
        printf("Workout %d:\n", i+1);
        printf("Duration: %d seconds\n", tracker->workouts[i].duration);
        printf("Calories Burned: %d\n\n", tracker->workouts[i].caloriesBurned);
    }
}

// Main function
int main() {
    // Initialize the fitness tracker
    FitnessTracker tracker;
    initFitnessTracker(&tracker);

    // Add some sample workouts
    addWorkout(&tracker, 30, 200);
    addWorkout(&tracker, 60, 400);
    addWorkout(&tracker, 45, 300);

    // Display the summary of all workouts
    displaySummary(&tracker);

    return 0;
}