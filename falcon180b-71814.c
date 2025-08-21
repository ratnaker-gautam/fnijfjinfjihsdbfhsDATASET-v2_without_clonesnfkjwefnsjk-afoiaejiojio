//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>

#define MAX_EXERCISES 50
#define MAX_DURATION 60 // Maximum duration in seconds

typedef struct {
    char name[50];
    int duration;
} Exercise;

void addExercise(Exercise* exercises, int count, char* name, int duration) {
    if (count >= MAX_EXERCISES) {
        printf("Error: Maximum number of exercises reached.\n");
        return;
    }

    strcpy(exercises[count].name, name);
    exercises[count].duration = duration;
    count++;
}

void displayExercises(Exercise* exercises, int count) {
    printf("Exercises:\n");
    for (int i = 0; i < count; i++) {
        printf("%s - %d seconds\n", exercises[i].name, exercises[i].duration);
    }
}

void startWorkout(Exercise* exercises, int count) {
    printf("Starting workout...\n");
    for (int i = 0; i < count; i++) {
        printf("Starting %s...\n", exercises[i].name);
        sleep(exercises[i].duration);
        printf("Finished %s.\n", exercises[i].name);
    }
}

int main() {
    Exercise exercises[MAX_EXERCISES];
    int count = 0;

    addExercise(exercises, count, "Jogging", 30);
    addExercise(exercises, count, "Push-ups", 20);
    addExercise(exercises, count, "Squats", 40);

    displayExercises(exercises, count);

    startWorkout(exercises, count);

    return 0;
}