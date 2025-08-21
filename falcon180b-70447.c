//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// define the maximum number of exercises that can be tracked
#define MAX_EXERCISES 10

// define the structure for an exercise
typedef struct {
    char name[50];
    int duration;
    int caloriesBurned;
} Exercise;

// define the structure for a workout
typedef struct {
    int numExercises;
    Exercise exercises[MAX_EXERCISES];
} Workout;

// function to add an exercise to a workout
void addExercise(Workout *workout, char *name, int duration, int caloriesBurned) {
    if (workout->numExercises >= MAX_EXERCISES) {
        printf("Error: Maximum number of exercises reached.\n");
        return;
    }

    strcpy(workout->exercises[workout->numExercises].name, name);
    workout->exercises[workout->numExercises].duration = duration;
    workout->exercises[workout->numExercises].caloriesBurned = caloriesBurned;

    workout->numExercises++;
}

// function to print a workout summary
void printWorkoutSummary(Workout *workout) {
    printf("Workout summary:\n");
    printf("Total exercises: %d\n", workout->numExercises);
    printf("Total duration: %d minutes\n", 0); // todo: calculate total duration
    printf("Total calories burned: %d\n", 0); // todo: calculate total calories burned
}

// main function
int main() {
    Workout workout;
    workout.numExercises = 0;

    // add some exercises to the workout
    addExercise(&workout, "Running", 30, 250);
    addExercise(&workout, "Cycling", 45, 350);

    // print the workout summary
    printWorkoutSummary(&workout);

    return 0;
}