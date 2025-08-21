//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of exercises that can be tracked
#define MAX_EXERCISES 100

// Define the structure for an exercise
typedef struct {
    char name[50];
    int reps;
    int sets;
    int weight;
} Exercise;

// Define the structure for a workout
typedef struct {
    int numExercises;
    Exercise exercises[MAX_EXERCISES];
} Workout;

// Function to initialize a workout with default values
void initWorkout(Workout *workout) {
    workout->numExercises = 0;
}

// Function to add an exercise to a workout
void addExercise(Workout *workout, char *name, int reps, int sets, int weight) {
    if (workout->numExercises >= MAX_EXERCISES) {
        printf("Error: Maximum number of exercises reached.\n");
        return;
    }

    strcpy(workout->exercises[workout->numExercises].name, name);
    workout->exercises[workout->numExercises].reps = reps;
    workout->exercises[workout->numExercises].sets = sets;
    workout->exercises[workout->numExercises].weight = weight;

    workout->numExercises++;
}

// Function to print a workout
void printWorkout(Workout *workout) {
    printf("Workout:\n");
    printf("Number of exercises: %d\n", workout->numExercises);

    for (int i = 0; i < workout->numExercises; i++) {
        printf("Exercise %d:\n", i+1);
        printf("Name: %s\n", workout->exercises[i].name);
        printf("Reps: %d\n", workout->exercises[i].reps);
        printf("Sets: %d\n", workout->exercises[i].sets);
        printf("Weight: %d\n", workout->exercises[i].weight);
        printf("\n");
    }
}

// Function to calculate the total weight lifted during a workout
int calcTotalWeight(Workout *workout) {
    int totalWeight = 0;

    for (int i = 0; i < workout->numExercises; i++) {
        totalWeight += workout->exercises[i].weight * workout->exercises[i].reps * workout->exercises[i].sets;
    }

    return totalWeight;
}

int main() {
    // Initialize a workout
    Workout workout;
    initWorkout(&workout);

    // Add exercises to the workout
    addExercise(&workout, "Bench Press", 3, 4, 100);
    addExercise(&workout, "Squat", 4, 3, 200);
    addExercise(&workout, "Deadlift", 2, 5, 300);

    // Print the workout
    printWorkout(&workout);

    // Calculate the total weight lifted during the workout
    int totalWeight = calcTotalWeight(&workout);
    printf("Total weight lifted: %d\n", totalWeight);

    return 0;
}