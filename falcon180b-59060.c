//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <math.h>

// Define the maximum number of steps to track
#define MAX_STEPS 10000

// Define the structure for a step
typedef struct Step {
    int time;
    int duration;
} Step;

// Define the structure for a workout
typedef struct Workout {
    int numSteps;
    Step steps[MAX_STEPS];
} Workout;

// Function to initialize a workout
void initWorkout(Workout *workout) {
    workout->numSteps = 0;
}

// Function to add a step to a workout
void addStep(Workout *workout, int duration) {
    if (workout->numSteps >= MAX_STEPS) {
        printf("Workout is full.\n");
        return;
    }

    Step step;
    step.time = time(NULL);
    step.duration = duration;

    workout->steps[workout->numSteps] = step;
    workout->numSteps++;
}

// Function to calculate the average step duration
double avgStepDuration(Workout *workout) {
    int totalDuration = 0;

    for (int i = 0; i < workout->numSteps; i++) {
        totalDuration += workout->steps[i].duration;
    }

    return (double) totalDuration / workout->numSteps;
}

// Function to calculate the total workout duration
double totalWorkoutDuration(Workout *workout) {
    int totalDuration = 0;

    for (int i = 0; i < workout->numSteps; i++) {
        totalDuration += workout->steps[i].duration;
    }

    return totalDuration;
}

int main() {
    // Initialize a workout
    Workout workout;
    initWorkout(&workout);

    // Add some steps to the workout
    addStep(&workout, 60);
    addStep(&workout, 75);
    addStep(&workout, 90);

    // Print the average step duration
    printf("Average step duration: %.2f seconds\n", avgStepDuration(&workout));

    // Print the total workout duration
    printf("Total workout duration: %d seconds\n", totalWorkoutDuration(&workout));

    return 0;
}