//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of exercises
#define MAX_EXERCISES 10

// Define the structure for an exercise
typedef struct {
    char name[50];
    int duration;
    int calories;
} Exercise;

// Define the structure for a workout
typedef struct {
    char date[20];
    int numExercises;
    Exercise exercises[MAX_EXERCISES];
} Workout;

// Function to add an exercise to a workout
void addExercise(Workout *workout, char *name, int duration, int calories) {
    int i;
    for (i = 0; i < workout->numExercises; i++) {
        if (strcmp(workout->exercises[i].name, name) == 0) {
            // Exercise already exists, update duration and calories
            workout->exercises[i].duration += duration;
            workout->exercises[i].calories += calories;
            return;
        }
    }
    // Exercise does not exist, add it
    strcpy(workout->exercises[i].name, name);
    workout->exercises[i].duration = duration;
    workout->exercises[i].calories = calories;
    workout->numExercises++;
}

// Function to print a workout summary
void printWorkoutSummary(Workout *workout) {
    printf("Workout on %s:\n", workout->date);
    printf("Number of exercises: %d\n", workout->numExercises);
    printf("Total duration: %d minutes\n", workout->exercises[0].duration);
    printf("Total calories burned: %d\n", workout->exercises[0].calories);
}

// Main function
int main() {
    Workout workout;
    strcpy(workout.date, "14th February");
    workout.numExercises = 0;
    
    // Add exercises to the workout
    addExercise(&workout, "Running", 30, 300);
    addExercise(&workout, "Swimming", 45, 450);
    addExercise(&workout, "Cycling", 60, 600);
    
    // Print workout summary
    printWorkoutSummary(&workout);
    
    return 0;
}