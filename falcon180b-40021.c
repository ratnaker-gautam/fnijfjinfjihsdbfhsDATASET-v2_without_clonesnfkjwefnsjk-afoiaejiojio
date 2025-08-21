//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORKOUTS 10
#define MAX_WORKOUT_NAME_LENGTH 50

typedef struct {
    char name[MAX_WORKOUT_NAME_LENGTH];
    int duration;
    int calories;
} Workout;

void addWorkout(Workout* workouts, int numWorkouts, char* name, int duration, int calories) {
    if (numWorkouts >= MAX_WORKOUTS) {
        printf("Error: Maximum number of workouts reached.\n");
        return;
    }

    strncpy(workouts[numWorkouts].name, name, MAX_WORKOUT_NAME_LENGTH);
    workouts[numWorkouts].duration = duration;
    workouts[numWorkouts].calories = calories;

    numWorkouts++;
}

void printWorkout(Workout workout) {
    printf("Name: %s\n", workout.name);
    printf("Duration: %d minutes\n", workout.duration);
    printf("Calories burned: %d\n", workout.calories);
}

void printWorkouts(Workout* workouts, int numWorkouts) {
    printf("Workouts:\n");
    for (int i = 0; i < numWorkouts; i++) {
        printWorkout(workouts[i]);
    }
}

int main() {
    srand(time(NULL));

    Workout workouts[MAX_WORKOUTS];
    int numWorkouts = 0;

    addWorkout(workouts, numWorkouts, "Running", 30, 300);
    addWorkout(workouts, numWorkouts, "Swimming", 45, 450);
    addWorkout(workouts, numWorkouts, "Cycling", 60, 600);

    printWorkouts(workouts, numWorkouts);

    return 0;
}