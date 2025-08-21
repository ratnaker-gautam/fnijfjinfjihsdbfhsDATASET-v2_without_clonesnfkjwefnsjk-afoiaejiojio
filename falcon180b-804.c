//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 50
#define MAX_EXERCISE_LENGTH 50
#define MAX_EXERCISES 10
#define MAX_DAYS 7

typedef struct {
    char name[MAX_NAME_LENGTH];
    int age;
    int weight;
    int height;
} Person;

typedef struct {
    char name[MAX_EXERCISE_LENGTH];
    int caloriesBurned;
} Exercise;

typedef struct {
    Person person;
    Exercise exercises[MAX_EXERCISES];
} FitnessTracker;

void initializeFitnessTracker(FitnessTracker* tracker) {
    strcpy(tracker->person.name, "John Doe");
    tracker->person.age = 30;
    tracker->person.weight = 80;
    tracker->person.height = 180;

    for (int i = 0; i < MAX_EXERCISES; i++) {
        strcpy(tracker->exercises[i].name, "Exercise");
        tracker->exercises[i].caloriesBurned = 0;
    }
}

void addExercise(FitnessTracker* tracker, char* exerciseName, int caloriesBurned) {
    for (int i = 0; i < MAX_EXERCISES; i++) {
        if (strcmp(tracker->exercises[i].name, exerciseName) == 0) {
            tracker->exercises[i].caloriesBurned += caloriesBurned;
            return;
        }
    }

    strcpy(tracker->exercises[MAX_EXERCISES - 1].name, exerciseName);
    tracker->exercises[MAX_EXERCISES - 1].caloriesBurned = caloriesBurned;
}

void printFitnessTracker(FitnessTracker* tracker) {
    printf("Name: %s\n", tracker->person.name);
    printf("Age: %d\n", tracker->person.age);
    printf("Weight: %d\n", tracker->person.weight);
    printf("Height: %d\n", tracker->person.height);

    for (int i = 0; i < MAX_EXERCISES; i++) {
        printf("Exercise %d: %s - %d calories burned\n", i + 1, tracker->exercises[i].name, tracker->exercises[i].caloriesBurned);
    }
}

int main() {
    FitnessTracker tracker;

    initializeFitnessTracker(&tracker);

    addExercise(&tracker, "Running", 300);
    addExercise(&tracker, "Swimming", 200);
    addExercise(&tracker, "Cycling", 150);

    printFitnessTracker(&tracker);

    return 0;
}