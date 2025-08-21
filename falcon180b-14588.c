//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_DAYS 365
#define MAX_WORKOUTS 10

typedef struct {
    char name[50];
    int distance;
    int duration;
    int calories;
} Workout;

typedef struct {
    int numWorkouts;
    Workout workouts[MAX_WORKOUTS];
} Day;

typedef struct {
    int numDays;
    Day days[MAX_DAYS];
} FitnessTracker;

void initializeFitnessTracker(FitnessTracker* tracker) {
    tracker->numDays = 0;
}

void addDay(FitnessTracker* tracker) {
    Day* day = &tracker->days[tracker->numDays];
    day->numWorkouts = 0;
    for (int i = 0; i < MAX_WORKOUTS; i++) {
        day->workouts[i].distance = 0;
        day->workouts[i].duration = 0;
        day->workouts[i].calories = 0;
    }
    tracker->numDays++;
}

void addWorkout(FitnessTracker* tracker, const char* name, int distance, int duration, int calories) {
    Day* day = &tracker->days[tracker->numDays - 1];
    if (day->numWorkouts >= MAX_WORKOUTS) {
        printf("Error: Maximum number of workouts per day reached.\n");
        return;
    }
    strcpy(day->workouts[day->numWorkouts].name, name);
    day->workouts[day->numWorkouts].distance = distance;
    day->workouts[day->numWorkouts].duration = duration;
    day->workouts[day->numWorkouts].calories = calories;
    day->numWorkouts++;
}

void printWorkout(const Workout* workout) {
    printf("%s: Distance - %d, Duration - %d, Calories burned - %d\n", workout->name, workout->distance, workout->duration, workout->calories);
}

void printDay(const Day* day) {
    printf("Day %d:\n", day->numWorkouts);
    for (int i = 0; i < day->numWorkouts; i++) {
        printWorkout(&day->workouts[i]);
    }
}

void printFitnessTracker(const FitnessTracker* tracker) {
    for (int i = 0; i < tracker->numDays; i++) {
        printDay(&tracker->days[i]);
    }
}

int main() {
    FitnessTracker tracker;
    initializeFitnessTracker(&tracker);

    addDay(&tracker);
    addWorkout(&tracker, "Running", 5000, 30, 300);
    addWorkout(&tracker, "Swimming", 2000, 45, 400);

    printFitnessTracker(&tracker);

    return 0;
}