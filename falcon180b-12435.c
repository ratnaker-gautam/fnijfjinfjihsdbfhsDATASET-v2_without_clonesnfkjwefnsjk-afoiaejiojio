//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_WORKOUTS 100
#define MAX_NAME_LEN 20

typedef struct {
    char name[MAX_NAME_LEN];
    int duration;
    int calories;
    time_t start_time;
    time_t end_time;
} Workout;

Workout workouts[MAX_WORKOUTS];
int num_workouts = 0;

void add_workout(char* name, int duration, int calories) {
    if (num_workouts >= MAX_WORKOUTS) {
        printf("Error: Maximum number of workouts reached.\n");
        return;
    }

    strncpy(workouts[num_workouts].name, name, MAX_NAME_LEN);
    workouts[num_workouts].duration = duration;
    workouts[num_workouts].calories = calories;

    time(&workouts[num_workouts].start_time);
    workouts[num_workouts].end_time = 0;

    num_workouts++;
}

void end_workout() {
    if (num_workouts == 0) {
        printf("Error: No workout in progress.\n");
        return;
    }

    time(&workouts[num_workouts-1].end_time);
}

void print_workout_summary() {
    int total_duration = 0;
    int total_calories = 0;

    printf("Workout Summary:\n");
    for (int i = 0; i < num_workouts; i++) {
        if (workouts[i].end_time == 0) {
            continue;
        }

        int duration = difftime(workouts[i].end_time, workouts[i].start_time);
        int calories = (int) (duration * (double) workouts[i].calories / 60.0);

        printf("Name: %s\n", workouts[i].name);
        printf("Duration: %d minutes\n", duration);
        printf("Calories burned: %d\n", calories);

        total_duration += duration;
        total_calories += calories;
    }

    printf("\nTotal duration: %d minutes\n", total_duration);
    printf("Total calories burned: %d\n", total_calories);
}

int main() {
    add_workout("Running", 30, 300);
    add_workout("Biking", 45, 400);

    end_workout();
    end_workout();

    print_workout_summary();

    return 0;
}