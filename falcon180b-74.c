//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_EXERCISES 10
#define MAX_STEPS 10000

typedef struct {
    char name[50];
    int duration;
    int stepCount;
} Exercise;

void addExercise(Exercise* exercises, int numExercises, char* name, int duration, int stepCount) {
    if (numExercises >= MAX_EXERCISES) {
        printf("Error: maximum number of exercises reached.\n");
        return;
    }

    strcpy(exercises[numExercises].name, name);
    exercises[numExercises].duration = duration;
    exercises[numExercises].stepCount = stepCount;

    numExercises++;
}

void displayExercises(Exercise* exercises, int numExercises) {
    printf("Exercises:\n");
    for (int i = 0; i < numExercises; i++) {
        printf("%s - Duration: %d minutes - Steps: %d\n", exercises[i].name, exercises[i].duration, exercises[i].stepCount);
    }
}

void startExercise(Exercise* exercises, int numExercises, int exerciseIndex) {
    if (exerciseIndex >= numExercises) {
        printf("Error: exercise not found.\n");
        return;
    }

    time_t startTime = time(NULL);
    while (difftime(time(NULL), startTime) < exercises[exerciseIndex].duration * 60) {
        printf("Exercise in progress...\n");
        sleep(1);
    }

    printf("Exercise completed!\n");
}

void trackSteps(int* stepCount) {
    printf("Tracking steps...\n");
    for (int i = 0; i < MAX_STEPS; i++) {
        (*stepCount)++;
        printf("%d steps taken.\n", *stepCount);
    }
}

int main() {
    Exercise exercises[MAX_EXERCISES];
    int numExercises = 0;

    addExercise(exercises, numExercises, "Running", 30, 5000);
    addExercise(exercises, numExercises, "Walking", 60, 10000);

    displayExercises(exercises, numExercises);

    int exerciseIndex = 0;
    while (exerciseIndex < numExercises) {
        printf("Enter exercise index: ");
        scanf("%d", &exerciseIndex);

        startExercise(exercises, numExercises, exerciseIndex);
    }

    int stepCount = 0;
    trackSteps(&stepCount);

    return 0;
}