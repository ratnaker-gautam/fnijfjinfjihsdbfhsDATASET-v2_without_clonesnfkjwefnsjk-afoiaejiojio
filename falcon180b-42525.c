//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define MAX_WORKOUTS 100
#define MAX_WORKOUT_NAME_SIZE 50
#define MAX_WORKOUT_DURATION_MINUTES 120

typedef struct {
    char name[MAX_WORKOUT_NAME_SIZE];
    int duration;
} Workout;

Workout workouts[MAX_WORKOUTS];
int num_workouts = 0;

void add_workout(const char* name, int duration) {
    if (num_workouts >= MAX_WORKOUTS) {
        printf("Error: Maximum number of workouts reached.\n");
        return;
    }
    strncpy(workouts[num_workouts].name, name, MAX_WORKOUT_NAME_SIZE);
    workouts[num_workouts].duration = duration;
    num_workouts++;
}

void print_workouts() {
    printf("Workouts:\n");
    for (int i = 0; i < num_workouts; i++) {
        printf("%s (%d minutes)\n", workouts[i].name, workouts[i].duration);
    }
}

void start_workout(const char* name) {
    for (int i = 0; i < num_workouts; i++) {
        if (strcmp(workouts[i].name, name) == 0) {
            time_t start_time = time(NULL);
            while (difftime(time(NULL), start_time) < workouts[i].duration * 60) {
                printf("%s (%d minutes remaining)\n", name, workouts[i].duration - (int)difftime(time(NULL), start_time) / 60);
                fflush(stdout);
                sleep(1);
            }
            printf("%s completed!\n", name);
            return;
        }
    }
    printf("Error: Workout not found.\n");
}

int main() {
    add_workout("Jogging", 30);
    add_workout("Swimming", 45);
    add_workout("Cycling", 60);

    print_workouts();

    start_workout("Jogging");

    return 0;
}