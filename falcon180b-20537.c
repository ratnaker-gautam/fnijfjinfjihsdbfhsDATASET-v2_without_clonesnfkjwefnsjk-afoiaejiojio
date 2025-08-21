//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORKOUTS 10
#define MAX_WORKOUT_NAME_LENGTH 50
#define MAX_WORKOUT_DURATION_MINUTES 120

typedef struct {
    char name[MAX_WORKOUT_NAME_LENGTH];
    int duration;
} workout_t;

workout_t workouts[MAX_WORKOUTS];
int num_workouts = 0;

void add_workout(char* name, int duration) {
    if (num_workouts >= MAX_WORKOUTS) {
        printf("Error: Cannot add more than %d workouts.\n", MAX_WORKOUTS);
        return;
    }

    strncpy(workouts[num_workouts].name, name, MAX_WORKOUT_NAME_LENGTH);
    workouts[num_workouts].duration = duration;
    num_workouts++;
}

void print_workouts() {
    printf("Workouts:\n");
    for (int i = 0; i < num_workouts; i++) {
        printf("%s (%d minutes)\n", workouts[i].name, workouts[i].duration);
    }
}

void start_workout(char* name) {
    for (int i = 0; i < num_workouts; i++) {
        if (strcmp(workouts[i].name, name) == 0) {
            int start_time = time(NULL);
            int end_time = start_time + workouts[i].duration * 60;

            while (difftime(time(NULL), start_time) < end_time) {
                printf("Working out...\n");
                fflush(stdout);
                sleep(1);
            }

            printf("Workout complete!\n");
            return;
        }
    }

    printf("Error: Workout not found.\n");
}

int main() {
    add_workout("Jogging", 30);
    add_workout("Swimming", 45);

    print_workouts();

    start_workout("Jogging");

    return 0;
}