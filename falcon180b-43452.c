//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORKOUTS 100

struct workout {
    char name[50];
    int duration;
    int calories;
    time_t start_time;
    time_t end_time;
};

void add_workout(struct workout *workouts, int num_workouts, char *name, int duration, int calories) {
    if (num_workouts == MAX_WORKOUTS) {
        printf("Error: Maximum number of workouts reached.\n");
        return;
    }

    strcpy(workouts[num_workouts].name, name);
    workouts[num_workouts].duration = duration;
    workouts[num_workouts].calories = calories;
    time(&workouts[num_workouts].start_time);

    printf("Workout added: %s (Duration: %d minutes, Calories burned: %d)\n", name, duration, calories);
    num_workouts++;
}

void display_workouts(struct workout *workouts, int num_workouts) {
    printf("\nWorkout summary:\n");
    printf("--------------------\n");
    printf("Name\tDuration\tCalories\n");

    for (int i = 0; i < num_workouts; i++) {
        printf("%s\t%d minutes\t%d\n", workouts[i].name, workouts[i].duration, workouts[i].calories);
    }
}

int main() {
    struct workout workouts[MAX_WORKOUTS];
    int num_workouts = 0;

    add_workout(workouts, num_workouts, "Running", 30, 300);
    add_workout(workouts, num_workouts, "Cycling", 45, 400);
    add_workout(workouts, num_workouts, "Swimming", 60, 500);

    display_workouts(workouts, num_workouts);

    return 0;
}