//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <string.h>

#define MAX_EXERCISES 20
#define MAX_STEPS 10000

typedef struct {
    char name[20];
    int duration;
    int steps;
} Exercise;

void add_exercise(Exercise* exercises, int num_exercises, char* name, int duration, int steps) {
    if (num_exercises >= MAX_EXERCISES) {
        printf("Error: Maximum number of exercises reached.\n");
        return;
    }

    strncpy(exercises[num_exercises].name, name, 20);
    exercises[num_exercises].duration = duration;
    exercises[num_exercises].steps = steps;

    num_exercises++;
}

void display_exercises(Exercise* exercises, int num_exercises) {
    for (int i = 0; i < num_exercises; i++) {
        printf("%s - %d minutes - %d steps\n", exercises[i].name, exercises[i].duration, exercises[i].steps);
    }
}

void start_workout(Exercise* exercises, int num_exercises) {
    int current_exercise = 0;
    int steps = 0;

    while (current_exercise < num_exercises) {
        printf("Starting %s...\n", exercises[current_exercise].name);

        int duration = exercises[current_exercise].duration;
        int target_steps = exercises[current_exercise].steps;

        time_t start_time = time(NULL);

        while (time(NULL) - start_time < duration) {
            steps++;

            if (steps >= target_steps) {
                printf("Completed %s!\n", exercises[current_exercise].name);
                break;
            }
        }

        if (steps < target_steps) {
            printf("Failed to complete %s.\n", exercises[current_exercise].name);
        }

        current_exercise++;
    }
}

int main() {
    Exercise exercises[MAX_EXERCISES];
    int num_exercises = 0;

    add_exercise(exercises, num_exercises, "Jogging", 30, 5000);
    add_exercise(exercises, num_exercises, "Swimming", 45, 8000);
    add_exercise(exercises, num_exercises, "Cycling", 60, 10000);

    display_exercises(exercises, num_exercises);

    start_workout(exercises, num_exercises);

    return 0;
}