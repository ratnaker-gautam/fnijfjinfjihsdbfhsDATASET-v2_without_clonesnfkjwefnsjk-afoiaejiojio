//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

struct workout {
    char *name;
    time_t start_time;
    time_t end_time;
    int duration;
};

void add_workout(struct workout *workouts, int num_workouts, char *name) {
    if (num_workouts == 0) {
        fprintf(stderr, "No workouts added yet.\n");
        return;
    }

    struct workout *last_workout = &workouts[num_workouts - 1];

    if (strcmp(last_workout->name, name) == 0) {
        fprintf(stderr, "Workout \"%s\" already exists.\n", name);
        return;
    }

    workouts[num_workouts].name = strdup(name);
    workouts[num_workouts].start_time = time(NULL);
    workouts[num_workouts].duration = 0;

    fprintf(stdout, "Workout \"%s\" added.\n", name);
}

void end_workout(struct workout *workouts, int num_workouts) {
    if (num_workouts == 0) {
        fprintf(stderr, "No workouts added yet.\n");
        return;
    }

    struct workout *last_workout = &workouts[num_workouts - 1];

    if (last_workout->start_time == 0) {
        fprintf(stderr, "No workout started yet.\n");
        return;
    }

    time_t end_time = time(NULL);
    last_workout->end_time = end_time;
    last_workout->duration = end_time - last_workout->start_time;

    fprintf(stdout, "Workout \"%s\" ended. Duration: %d seconds.\n", last_workout->name, last_workout->duration);
}

void list_workouts(struct workout *workouts, int num_workouts) {
    if (num_workouts == 0) {
        fprintf(stdout, "No workouts added yet.\n");
        return;
    }

    for (int i = 0; i < num_workouts; i++) {
        struct workout *workout = &workouts[i];
        fprintf(stdout, "Workout \"%s\", Duration: %d seconds\n", workout->name, workout->duration);
    }
}

int main() {
    struct workout workouts[10];
    int num_workouts = 0;

    add_workout(workouts, num_workouts, "Jogging");
    add_workout(workouts, num_workouts, "Swimming");

    end_workout(workouts, num_workouts);

    list_workouts(workouts, num_workouts);

    return 0;
}