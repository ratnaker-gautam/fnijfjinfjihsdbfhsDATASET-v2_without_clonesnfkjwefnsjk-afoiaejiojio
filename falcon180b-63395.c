//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Define the maximum number of exercises that can be tracked
#define MAX_EXERCISES 10

// Define the structure for an exercise
typedef struct {
    char name[50];
    int reps;
    int sets;
    double weight;
} Exercise;

// Define the structure for a workout
typedef struct {
    int numExercises;
    Exercise exercises[MAX_EXERCISES];
} Workout;

// Function to calculate the total weight lifted for a given exercise
double calculateTotalWeight(Exercise exercise) {
    return exercise.reps * exercise.sets * exercise.weight;
}

// Function to calculate the total weight lifted for a given workout
double calculateTotalWorkoutWeight(Workout workout) {
    double totalWeight = 0;
    for (int i = 0; i < workout.numExercises; i++) {
        totalWeight += calculateTotalWeight(workout.exercises[i]);
    }
    return totalWeight;
}

// Function to print a workout summary
void printWorkoutSummary(Workout workout) {
    printf("Workout Summary:\n");
    printf("Total exercises: %d\n", workout.numExercises);
    printf("Total weight lifted: %.2f lbs\n", calculateTotalWorkoutWeight(workout));
}

int main() {
    // Create a sample workout
    Workout workout;
    workout.numExercises = 3;
    strcpy(workout.exercises[0].name, "Bench Press");
    workout.exercises[0].reps = 10;
    workout.exercises[0].sets = 3;
    workout.exercises[0].weight = 100;

    strcpy(workout.exercises[1].name, "Squat");
    workout.exercises[1].reps = 8;
    workout.exercises[1].sets = 4;
    workout.exercises[1].weight = 150;

    strcpy(workout.exercises[2].name, "Deadlift");
    workout.exercises[2].reps = 6;
    workout.exercises[2].sets = 5;
    workout.exercises[2].weight = 200;

    // Print the workout summary
    printWorkoutSummary(workout);

    return 0;
}