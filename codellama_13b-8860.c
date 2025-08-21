//Code Llama-13B DATASET v1.0 Category: Fitness Tracker ; Style: scalable
// Scalable Fitness Tracker

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NAME_LEN 100
#define MAX_EXERCISES 100
#define MAX_SETS 100
#define MAX_REPS 100

typedef struct {
    char name[MAX_NAME_LEN];
    float weight;
    int reps;
    int sets;
} Exercise;

typedef struct {
    char name[MAX_NAME_LEN];
    Exercise exercises[MAX_EXERCISES];
    int num_exercises;
} Workout;

typedef struct {
    char name[MAX_NAME_LEN];
    Workout workouts[MAX_SETS];
    int num_workouts;
} FitnessTracker;

void print_exercise(Exercise exercise) {
    printf("Exercise: %s\n", exercise.name);
    printf("Weight: %f\n", exercise.weight);
    printf("Reps: %d\n", exercise.reps);
    printf("Sets: %d\n", exercise.sets);
}

void print_workout(Workout workout) {
    printf("Workout: %s\n", workout.name);
    for (int i = 0; i < workout.num_exercises; i++) {
        print_exercise(workout.exercises[i]);
    }
}

void print_fitness_tracker(FitnessTracker tracker) {
    printf("Fitness Tracker: %s\n", tracker.name);
    for (int i = 0; i < tracker.num_workouts; i++) {
        print_workout(tracker.workouts[i]);
    }
}

int main() {
    FitnessTracker tracker;
    strcpy(tracker.name, "My Fitness Tracker");
    tracker.num_workouts = 3;

    // Workout 1
    Workout workout1;
    strcpy(workout1.name, "Workout 1");
    workout1.num_exercises = 2;

    Exercise exercise1;
    strcpy(exercise1.name, "Bench Press");
    exercise1.weight = 120;
    exercise1.reps = 10;
    exercise1.sets = 3;

    Exercise exercise2;
    strcpy(exercise2.name, "Deadlifts");
    exercise2.weight = 200;
    exercise2.reps = 12;
    exercise2.sets = 4;

    workout1.exercises[0] = exercise1;
    workout1.exercises[1] = exercise2;

    // Workout 2
    Workout workout2;
    strcpy(workout2.name, "Workout 2");
    workout2.num_exercises = 3;

    Exercise exercise3;
    strcpy(exercise3.name, "Squats");
    exercise3.weight = 150;
    exercise3.reps = 10;
    exercise3.sets = 3;

    Exercise exercise4;
    strcpy(exercise4.name, "Pull-ups");
    exercise4.weight = 100;
    exercise4.reps = 12;
    exercise4.sets = 4;

    Exercise exercise5;
    strcpy(exercise5.name, "Lunges");
    exercise5.weight = 120;
    exercise5.reps = 10;
    exercise5.sets = 3;

    workout2.exercises[0] = exercise3;
    workout2.exercises[1] = exercise4;
    workout2.exercises[2] = exercise5;

    // Workout 3
    Workout workout3;
    strcpy(workout3.name, "Workout 3");
    workout3.num_exercises = 1;

    Exercise exercise6;
    strcpy(exercise6.name, "Burpees");
    exercise6.weight = 0;
    exercise6.reps = 10;
    exercise6.sets = 3;

    workout3.exercises[0] = exercise6;

    tracker.workouts[0] = workout1;
    tracker.workouts[1] = workout2;
    tracker.workouts[2] = workout3;

    print_fitness_tracker(tracker);

    return 0;
}