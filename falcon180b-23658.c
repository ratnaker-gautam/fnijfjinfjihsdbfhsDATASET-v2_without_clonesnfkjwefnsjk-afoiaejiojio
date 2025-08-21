//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define MAX_WORKOUTS 100
#define MAX_WORKOUT_NAME_LENGTH 50
#define MAX_WORKOUT_DURATION 10000 // 10,000 seconds = 2 hours 46 minutes 40 seconds

typedef struct {
    char name[MAX_WORKOUT_NAME_LENGTH];
    time_t start_time;
    time_t end_time;
    int duration;
} Workout;

Workout workouts[MAX_WORKOUTS];
int num_workouts = 0;

void add_workout(char *name) {
    if (num_workouts >= MAX_WORKOUTS) {
        printf("Error: Maximum number of workouts reached.\n");
        return;
    }

    strncpy(workouts[num_workouts].name, name, MAX_WORKOUT_NAME_LENGTH);
    workouts[num_workouts].start_time = time(NULL);
    workouts[num_workouts].end_time = 0;
    workouts[num_workouts].duration = 0;

    num_workouts++;
}

void end_workout() {
    if (num_workouts == 0) {
        printf("Error: No workout in progress.\n");
        return;
    }

    time_t end_time = time(NULL);
    int duration = difftime(end_time, workouts[num_workouts - 1].start_time);

    if (duration > MAX_WORKOUT_DURATION) {
        printf("Error: Workout duration exceeded maximum limit.\n");
        return;
    }

    workouts[num_workouts - 1].end_time = end_time;
    workouts[num_workouts - 1].duration = duration;
}

void print_workouts() {
    if (num_workouts == 0) {
        printf("No workouts yet.\n");
        return;
    }

    printf("Workout History:\n");
    for (int i = 0; i < num_workouts; i++) {
        if (workouts[i].end_time == 0) {
            printf(" * %s (in progress)\n", workouts[i].name);
        } else {
            printf(" * %s - %d seconds\n", workouts[i].name, workouts[i].duration);
        }
    }
}

int main() {
    add_workout("Running");
    end_workout();
    add_workout("Cycling");
    end_workout();
    print_workouts();

    return 0;
}