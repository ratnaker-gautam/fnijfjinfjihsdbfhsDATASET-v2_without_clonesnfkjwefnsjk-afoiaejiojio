//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_EXERCISES 10
#define MAX_NAME_LENGTH 50
#define MAX_DESCRIPTION_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    char description[MAX_DESCRIPTION_LENGTH];
    int duration;
    int calories;
} Exercise;

typedef struct {
    Exercise exercises[MAX_EXERCISES];
    int numExercises;
} FitnessTracker;

void addExercise(FitnessTracker* tracker, char* name, char* description, int duration, int calories) {
    if (tracker->numExercises >= MAX_EXERCISES) {
        printf("Error: Maximum number of exercises reached.\n");
        return;
    }

    strcpy(tracker->exercises[tracker->numExercises].name, name);
    strcpy(tracker->exercises[tracker->numExercises].description, description);
    tracker->exercises[tracker->numExercises].duration = duration;
    tracker->exercises[tracker->numExercises].calories = calories;

    tracker->numExercises++;
}

void displayExercises(FitnessTracker* tracker) {
    printf("Name\tDescription\tDuration\tCalories\n");

    for (int i = 0; i < tracker->numExercises; i++) {
        printf("%-25s", tracker->exercises[i].name);
        printf("%-50s", tracker->exercises[i].description);
        printf("%-10d", tracker->exercises[i].duration);
        printf("%-10d\n", tracker->exercises[i].calories);
    }
}

int main() {
    FitnessTracker tracker;
    tracker.numExercises = 0;

    addExercise(&tracker, "Running", "Jogging for 30 minutes", 30, 300);
    addExercise(&tracker, "Swimming", "Swimming laps for 45 minutes", 45, 500);
    addExercise(&tracker, "Cycling", "Riding a stationary bike for 60 minutes", 60, 600);

    displayExercises(&tracker);

    return 0;
}