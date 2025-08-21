//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_WORKOUTS 10
#define MAX_WORKOUT_NAME_LENGTH 50
#define MAX_WORKOUT_DURATION_MINUTES 60
#define MAX_WORKOUT_DURATION_SECONDS 60

typedef struct {
    char name[MAX_WORKOUT_NAME_LENGTH];
    int duration_minutes;
    int duration_seconds;
    time_t start_time;
    time_t end_time;
} workout_t;

workout_t workouts[MAX_WORKOUTS];
int num_workouts = 0;

void add_workout(char* name, int duration) {
    if (num_workouts >= MAX_WORKOUTS) {
        printf("Error: Maximum number of workouts reached!\n");
        return;
    }

    workout_t* new_workout = &workouts[num_workouts];
    strncpy(new_workout->name, name, MAX_WORKOUT_NAME_LENGTH);
    new_workout->duration_minutes = duration / 60;
    new_workout->duration_seconds = duration % 60;
    new_workout->start_time = time(NULL);
    num_workouts++;
}

void end_workout() {
    if (num_workouts == 0) {
        printf("Error: No workout started!\n");
        return;
    }

    workout_t* current_workout = &workouts[num_workouts - 1];
    current_workout->end_time = time(NULL);
}

void print_workouts() {
    if (num_workouts == 0) {
        printf("No workouts yet!\n");
        return;
    }

    printf("Workout Name\tDuration\n");
    for (int i = 0; i < num_workouts; i++) {
        workout_t* current_workout = &workouts[i];
        printf("%s\t%d:%02d\n", current_workout->name, current_workout->duration_minutes, current_workout->duration_seconds);
    }
}

int main() {
    add_workout("Running", 30);
    add_workout("Swimming", 45);
    end_workout();
    add_workout("Cycling", 60);
    end_workout();
    print_workouts();

    return 0;
}