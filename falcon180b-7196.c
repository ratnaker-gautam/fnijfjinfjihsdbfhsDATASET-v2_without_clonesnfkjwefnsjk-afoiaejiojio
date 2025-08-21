//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EXERCISES 10
#define MAX_DAYS 30

typedef struct {
    char name[50];
    int duration;
    int caloriesBurned;
} Exercise;

typedef struct {
    int year;
    int month;
    int day;
} Date;

typedef struct {
    Exercise exercises[MAX_EXERCISES];
    int numExercises;
    Date dates[MAX_DAYS];
    int numDates;
} FitnessTracker;

void initFitnessTracker(FitnessTracker* tracker) {
    memset(tracker->exercises, 0, sizeof(Exercise) * MAX_EXERCISES);
    tracker->numExercises = 0;
    memset(tracker->dates, 0, sizeof(Date) * MAX_DAYS);
    tracker->numDates = 0;
}

void addExercise(FitnessTracker* tracker, const char* name, int duration, int caloriesBurned) {
    if (tracker->numExercises >= MAX_EXERCISES) {
        printf("Error: Maximum number of exercises reached!\n");
        return;
    }
    strcpy(tracker->exercises[tracker->numExercises].name, name);
    tracker->exercises[tracker->numExercises].duration = duration;
    tracker->exercises[tracker->numExercises].caloriesBurned = caloriesBurned;
    tracker->numExercises++;
}

void addDate(FitnessTracker* tracker, int year, int month, int day) {
    if (tracker->numDates >= MAX_DAYS) {
        printf("Error: Maximum number of dates reached!\n");
        return;
    }
    tracker->dates[tracker->numDates].year = year;
    tracker->dates[tracker->numDates].month = month;
    tracker->dates[tracker->numDates].day = day;
    tracker->numDates++;
}

void displayExercises(const FitnessTracker* tracker) {
    printf("Exercises:\n");
    for (int i = 0; i < tracker->numExercises; i++) {
        printf("%s - Duration: %d minutes - Calories burned: %d\n", tracker->exercises[i].name, tracker->exercises[i].duration, tracker->exercises[i].caloriesBurned);
    }
}

void displayDates(const FitnessTracker* tracker) {
    printf("\nDates:\n");
    for (int i = 0; i < tracker->numDates; i++) {
        printf("Year: %d, Month: %d, Day: %d\n", tracker->dates[i].year, tracker->dates[i].month, tracker->dates[i].day);
    }
}

int main() {
    FitnessTracker tracker;
    initFitnessTracker(&tracker);

    addExercise(&tracker, "Running", 30, 300);
    addExercise(&tracker, "Swimming", 45, 400);
    addExercise(&tracker, "Cycling", 60, 500);

    addDate(&tracker, 2022, 1, 1);
    addDate(&tracker, 2022, 1, 3);
    addDate(&tracker, 2022, 1, 5);

    displayExercises(&tracker);
    displayDates(&tracker);

    return 0;
}