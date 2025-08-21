//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>

#define MAX_WORKOUTS 10
#define MAX_NAME_LENGTH 50
#define MAX_DESCRIPTION_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    char description[MAX_DESCRIPTION_LENGTH];
} Workout;

typedef struct {
    Workout workouts[MAX_WORKOUTS];
    int numWorkouts;
} FitnessTracker;

void initFitnessTracker(FitnessTracker* tracker) {
    tracker->numWorkouts = 0;
}

void addWorkout(FitnessTracker* tracker, char* name, char* description) {
    if (tracker->numWorkouts >= MAX_WORKOUTS) {
        printf("Error: Cannot add more than %d workouts.\n", MAX_WORKOUTS);
        return;
    }

    strcpy(tracker->workouts[tracker->numWorkouts].name, name);
    strcpy(tracker->workouts[tracker->numWorkouts].description, description);

    tracker->numWorkouts++;
}

void printWorkout(Workout workout) {
    printf("Name: %s\n", workout.name);
    printf("Description: %s\n", workout.description);
}

void printWorkouts(FitnessTracker tracker) {
    printf("Workouts:\n");
    for (int i = 0; i < tracker.numWorkouts; i++) {
        printWorkout(tracker.workouts[i]);
    }
}

int main() {
    FitnessTracker tracker;
    initFitnessTracker(&tracker);

    addWorkout(&tracker, "Push-Ups", "Strengthens chest, shoulders, and triceps");
    addWorkout(&tracker, "Squats", "Builds leg muscles and improves overall strength");
    addWorkout(&tracker, "Plank", "Improves core stability and posture");

    printWorkouts(tracker);

    return 0;
}