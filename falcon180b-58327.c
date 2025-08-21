//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_WORKOUTS 5
#define NUM_EXERCISES 3

struct workout {
    char name[50];
    int duration;
    int calories_burned;
};

struct exercise {
    char name[50];
    int duration;
    int calories_burned;
};

void print_workout(struct workout w) {
    printf("Workout: %s\n", w.name);
    printf("Duration: %d minutes\n", w.duration);
    printf("Calories burned: %d\n", w.calories_burned);
}

void print_exercise(struct exercise e) {
    printf("Exercise: %s\n", e.name);
    printf("Duration: %d minutes\n", e.duration);
    printf("Calories burned: %d\n", e.calories_burned);
}

int main() {
    int i, j;
    struct workout workouts[NUM_WORKOUTS];
    struct exercise exercises[NUM_EXERCISES];

    // Initialize workouts
    for (i = 0; i < NUM_WORKOUTS; i++) {
        workouts[i].duration = rand() % 60 + 1; // Random duration between 1 and 60 minutes
        workouts[i].calories_burned = (int) (workouts[i].duration * (double) rand() / RAND_MAX); // Random calories burned based on duration
        strcpy(workouts[i].name, "Workout ");
        strcat(workouts[i].name, (char) ('A' + i));
    }

    // Initialize exercises
    for (i = 0; i < NUM_EXERCISES; i++) {
        exercises[i].duration = rand() % 60 + 1; // Random duration between 1 and 60 minutes
        exercises[i].calories_burned = (int) (exercises[i].duration * (double) rand() / RAND_MAX); // Random calories burned based on duration
        strcpy(exercises[i].name, "Exercise ");
        strcat(exercises[i].name, (char) ('A' + i));
    }

    // Print workouts
    for (i = 0; i < NUM_WORKOUTS; i++) {
        print_workout(workouts[i]);
    }

    // Print exercises
    for (i = 0; i < NUM_EXERCISES; i++) {
        print_exercise(exercises[i]);
    }

    return 0;
}