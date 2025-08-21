//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: introspective
#include <stdio.h>
#include <stdlib.h>

// Define the maximum number of exercises that can be tracked
#define MAX_EXERCISES 10

// Define the structure for each exercise
typedef struct {
    char name[50];
    int duration;
    int caloriesBurned;
} Exercise;

// Define the fitness tracker structure
typedef struct {
    char name[50];
    int age;
    int weight;
    Exercise exercises[MAX_EXERCISES];
    int numExercises;
} FitnessTracker;

// Function to add an exercise to the fitness tracker
void addExercise(FitnessTracker* tracker, char* exerciseName, int duration, int caloriesBurned) {
    if (tracker->numExercises >= MAX_EXERCISES) {
        printf("Error: Maximum number of exercises reached.\n");
        return;
    }

    strcpy(tracker->exercises[tracker->numExercises].name, exerciseName);
    tracker->exercises[tracker->numExercises].duration = duration;
    tracker->exercises[tracker->numExercises].caloriesBurned = caloriesBurned;

    tracker->numExercises++;
}

// Function to display the fitness tracker information
void displayFitnessTracker(FitnessTracker* tracker) {
    printf("Name: %s\n", tracker->name);
    printf("Age: %d\n", tracker->age);
    printf("Weight: %d\n", tracker->weight);

    printf("\nExercises:\n");
    for (int i = 0; i < tracker->numExercises; i++) {
        printf("- %s (Duration: %d minutes, Calories burned: %d)\n", tracker->exercises[i].name, tracker->exercises[i].duration, tracker->exercises[i].caloriesBurned);
    }
}

// Main function
int main() {
    // Initialize the fitness tracker
    FitnessTracker tracker;
    strcpy(tracker.name, "John Doe");
    tracker.age = 30;
    tracker.weight = 80;

    // Add some exercises to the fitness tracker
    addExercise(&tracker, "Running", 30, 300);
    addExercise(&tracker, "Swimming", 45, 400);
    addExercise(&tracker, "Cycling", 60, 500);

    // Display the fitness tracker information
    displayFitnessTracker(&tracker);

    return 0;
}