//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_WORKOUTS 10
#define MAX_WORKOUT_NAME_LEN 50
#define MAX_WORKOUT_DURATION 100 // in seconds

typedef struct {
    char name[MAX_WORKOUT_NAME_LEN];
    int duration;
    time_t start_time;
    time_t end_time;
} workout_t;

void add_workout(workout_t *workouts, int num_workouts, char *name, int duration) {
    if (num_workouts >= MAX_WORKOUTS) {
        printf("Error: Maximum number of workouts reached.\n");
        return;
    }

    strncpy(workouts[num_workouts].name, name, MAX_WORKOUT_NAME_LEN);
    workouts[num_workouts].duration = duration;
    workouts[num_workouts].start_time = time(NULL);
    workouts[num_workouts].end_time = 0;

    num_workouts++;
}

void print_workouts(workout_t *workouts, int num_workouts) {
    printf("Workout Name\tDuration\tStart Time\tEnd Time\n");
    for (int i = 0; i < num_workouts; i++) {
        if (workouts[i].end_time == 0) {
            printf("%-50s\t%d\t%s\t\t\n", workouts[i].name, workouts[i].duration, ctime(&workouts[i].start_time));
        } else {
            printf("%-50s\t%d\t%s\t%s\n", workouts[i].name, workouts[i].duration, ctime(&workouts[i].start_time), ctime(&workouts[i].end_time));
        }
    }
}

int main() {
    workout_t workouts[MAX_WORKOUTS];
    int num_workouts = 0;

    add_workout(workouts, num_workouts, "Running", 30);
    add_workout(workouts, num_workouts, "Swimming", 45);

    print_workouts(workouts, num_workouts);

    return 0;
}