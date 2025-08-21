//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORKOUTS 10
#define MAX_WORKOUT_NAME_LENGTH 50
#define MAX_WORKOUT_DURATION 1000 // 1000 seconds = 16 minutes and 40 seconds

typedef struct {
    char name[MAX_WORKOUT_NAME_LENGTH];
    int duration;
} workout_t;

workout_t workouts[MAX_WORKOUTS];
int num_workouts = 0;

void add_workout(char* name, int duration) {
    if (num_workouts >= MAX_WORKOUTS) {
        printf("Error: Maximum number of workouts reached.\n");
        return;
    }

    strcpy(workouts[num_workouts].name, name);
    workouts[num_workouts].duration = duration;
    num_workouts++;
}

void remove_workout(int index) {
    if (index < 0 || index >= num_workouts) {
        printf("Error: Invalid workout index.\n");
        return;
    }

    for (int i = index; i < num_workouts - 1; i++) {
        strcpy(workouts[i].name, workouts[i+1].name);
        workouts[i].duration = workouts[i+1].duration;
    }

    num_workouts--;
}

void print_workouts() {
    printf("Workouts:\n");
    for (int i = 0; i < num_workouts; i++) {
        printf("%d. %s (%d seconds)\n", i+1, workouts[i].name, workouts[i].duration);
    }
}

void start_workout(int index) {
    if (index < 0 || index >= num_workouts) {
        printf("Error: Invalid workout index.\n");
        return;
    }

    time_t start_time = time(NULL);
    int elapsed_seconds = 0;

    while (elapsed_seconds < workouts[index].duration) {
        sleep(1);
        time_t current_time = time(NULL);
        elapsed_seconds = difftime(current_time, start_time);
    }

    printf("Workout '%s' completed in %d seconds.\n", workouts[index].name, workouts[index].duration);
}

int main() {
    add_workout("Jogging", 600);
    add_workout("Cycling", 800);
    add_workout("Swimming", 400);

    print_workouts();

    start_workout(0);

    print_workouts();

    remove_workout(1);

    print_workouts();

    return 0;
}