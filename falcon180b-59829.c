//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORKOUTS 10
#define MAX_EXERCISES 10
#define MAX_DURATION 60 // in seconds

typedef struct {
    char name[50];
    int duration;
} Exercise;

typedef struct {
    int num_exercises;
    Exercise exercises[MAX_EXERCISES];
} Workout;

void print_workout(Workout w) {
    printf("Workout:\n");
    printf("Number of exercises: %d\n", w.num_exercises);
    for (int i = 0; i < w.num_exercises; i++) {
        printf("Exercise %d: %s (%d seconds)\n", i+1, w.exercises[i].name, w.exercises[i].duration);
    }
}

int main() {
    srand(time(NULL)); // seed the random number generator with the current time

    int num_workouts = rand() % MAX_WORKOUTS + 1; // generate a random number of workouts between 1 and 10
    Workout workouts[num_workouts];

    for (int i = 0; i < num_workouts; i++) {
        workouts[i].num_exercises = rand() % MAX_EXERCISES + 1; // generate a random number of exercises between 1 and 10
        for (int j = 0; j < workouts[i].num_exercises; j++) {
            strcpy(workouts[i].exercises[j].name, "Exercise ");
            char suffix = 'A' + i; // generate a suffix for the exercise name based on the workout number
            workouts[i].exercises[j].name[8] = suffix;
            workouts[i].exercises[j].duration = rand() % MAX_DURATION + 1; // generate a random duration between 1 and 60 seconds
        }
    }

    int num_workouts_to_print = rand() % num_workouts + 1; // generate a random number of workouts to print between 1 and num_workouts
    printf("Today's workouts:\n");
    for (int i = 0; i < num_workouts_to_print; i++) {
        print_workout(workouts[i]);
    }

    return 0;
}