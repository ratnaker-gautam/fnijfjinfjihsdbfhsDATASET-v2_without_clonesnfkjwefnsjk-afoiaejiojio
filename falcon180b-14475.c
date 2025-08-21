//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_EXERCISES 10
#define MAX_WORKOUTS 50

typedef struct {
    char name[50];
    int duration;
    int calories;
} Exercise;

typedef struct {
    char name[50];
    int num_exercises;
    Exercise exercises[MAX_EXERCISES];
} Workout;

void add_exercise(Workout *workout) {
    int i;
    for (i = 0; i < workout->num_exercises; i++) {
        if (strcmp(workout->exercises[i].name, "") == 0) {
            printf("Enter exercise name: ");
            scanf("%s", workout->exercises[i].name);
            printf("Enter exercise duration (in minutes): ");
            scanf("%d", &workout->exercises[i].duration);
            printf("Enter exercise calories burned: ");
            scanf("%d", &workout->exercises[i].calories);
            return;
        }
    }
    printf("Workout is full.\n");
}

void view_workout(Workout workout) {
    int i;
    printf("Workout name: %s\n", workout.name);
    printf("Number of exercises: %d\n", workout.num_exercises);
    for (i = 0; i < workout.num_exercises; i++) {
        printf("Exercise %d:\n", i+1);
        printf("  Name: %s\n", workout.exercises[i].name);
        printf("  Duration: %d minutes\n", workout.exercises[i].duration);
        printf("  Calories burned: %d\n\n", workout.exercises[i].calories);
    }
}

void start_workout(Workout workout) {
    int i;
    time_t start_time, end_time;
    double elapsed_time;

    time(&start_time);

    for (i = 0; i < workout.num_exercises; i++) {
        printf("Starting exercise %s...\n", workout.exercises[i].name);
        printf("Press enter when finished.\n");
        getchar();
        time(&end_time);
        elapsed_time = difftime(end_time, start_time);
        printf("Exercise %s completed in %.2f minutes.\n\n", workout.exercises[i].name, elapsed_time/60.0);
    }
}

int main() {
    Workout workout;
    strcpy(workout.name, "My Workout");
    workout.num_exercises = 0;

    while (workout.num_exercises < MAX_EXERCISES) {
        add_exercise(&workout);
    }

    view_workout(workout);

    start_workout(workout);

    return 0;
}