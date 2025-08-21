//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORKOUTS 100
#define MAX_EXERCISES 10
#define MAX_SETS 5
#define MAX_REPS 50

typedef struct {
    char name[50];
    int calories;
    int duration;
} Workout;

typedef struct {
    char name[50];
    int reps;
    int sets;
} Exercise;

typedef struct {
    Workout workouts[MAX_WORKOUTS];
    int num_workouts;
    Exercise exercises[MAX_EXERCISES];
    int num_exercises;
} FitnessTracker;

void init_fitness_tracker(FitnessTracker* tracker) {
    tracker->num_workouts = 0;
    tracker->num_exercises = 0;
}

void add_workout(FitnessTracker* tracker, char* name, int calories, int duration) {
    if (tracker->num_workouts >= MAX_WORKOUTS) {
        printf("Error: Cannot add more workouts.\n");
        return;
    }

    strcpy(tracker->workouts[tracker->num_workouts].name, name);
    tracker->workouts[tracker->num_workouts].calories = calories;
    tracker->workouts[tracker->num_workouts].duration = duration;

    tracker->num_workouts++;
}

void add_exercise(FitnessTracker* tracker, char* name, int reps, int sets) {
    if (tracker->num_exercises >= MAX_EXERCISES) {
        printf("Error: Cannot add more exercises.\n");
        return;
    }

    strcpy(tracker->exercises[tracker->num_exercises].name, name);
    tracker->exercises[tracker->num_exercises].reps = reps;
    tracker->exercises[tracker->num_exercises].sets = sets;

    tracker->num_exercises++;
}

void print_workout(Workout workout) {
    printf("Name: %s\n", workout.name);
    printf("Calories: %d\n", workout.calories);
    printf("Duration: %d minutes\n", workout.duration);
}

void print_exercise(Exercise exercise) {
    printf("Name: %s\n", exercise.name);
    printf("Reps: %d\n", exercise.reps);
    printf("Sets: %d\n", exercise.sets);
}

int main() {
    FitnessTracker tracker;
    init_fitness_tracker(&tracker);

    add_workout(&tracker, "Running", 500, 30);
    add_workout(&tracker, "Swimming", 400, 45);

    add_exercise(&tracker, "Push-ups", 20, 3);
    add_exercise(&tracker, "Squats", 15, 4);

    print_workout(tracker.workouts[0]);
    print_workout(tracker.workouts[1]);

    print_exercise(tracker.exercises[0]);
    print_exercise(tracker.exercises[1]);

    return 0;
}