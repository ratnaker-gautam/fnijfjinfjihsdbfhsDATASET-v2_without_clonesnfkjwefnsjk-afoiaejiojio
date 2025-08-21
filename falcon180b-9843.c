//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_WORKOUTS 10
#define MAX_WORKOUT_NAME_LENGTH 50
#define MAX_WORKOUT_DURATION 1000 // 1000 seconds = 16.67 minutes

typedef struct {
    char name[MAX_WORKOUT_NAME_LENGTH];
    int duration;
    int caloriesBurned;
} workout_t;

void addWorkout(workout_t *workouts, int numWorkouts, char *name, int duration) {
    if (numWorkouts >= MAX_WORKOUTS) {
        printf("Cannot add more workouts, maximum limit reached.\n");
        return;
    }
    strcpy(workouts[numWorkouts].name, name);
    workouts[numWorkouts].duration = duration;
    workouts[numWorkouts].caloriesBurned = 0;
    numWorkouts++;
}

void startWorkout(workout_t *workouts, int numWorkouts, int workoutIndex) {
    workout_t *currentWorkout = &workouts[workoutIndex];
    time_t startTime = time(NULL);
    while (difftime(time(NULL), startTime) < currentWorkout->duration) {
        // Do the workout here
        currentWorkout->caloriesBurned++;
    }
    printf("Workout '%s' completed, %d calories burned.\n", currentWorkout->name, currentWorkout->caloriesBurned);
}

void viewWorkouts(workout_t *workouts, int numWorkouts) {
    for (int i = 0; i < numWorkouts; i++) {
        printf("%s - %d calories burned\n", workouts[i].name, workouts[i].caloriesBurned);
    }
}

int main() {
    workout_t workouts[MAX_WORKOUTS];
    int numWorkouts = 0;

    // Add some workouts
    addWorkout(workouts, numWorkouts, "Running", 300);
    addWorkout(workouts, numWorkouts, "Swimming", 400);
    addWorkout(workouts, numWorkouts, "Cycling", 500);

    // View all workouts
    printf("All workouts:\n");
    viewWorkouts(workouts, numWorkouts);

    // Start a workout
    int workoutIndex = 0;
    startWorkout(workouts, numWorkouts, workoutIndex);

    // View updated workouts
    printf("\nAll workouts after a workout:\n");
    viewWorkouts(workouts, numWorkouts);

    return 0;
}