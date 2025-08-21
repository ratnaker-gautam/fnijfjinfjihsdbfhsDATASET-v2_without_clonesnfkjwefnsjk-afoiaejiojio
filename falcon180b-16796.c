//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORKOUTS 100
#define MAX_REPS 100
#define MAX_SETS 10
#define MAX_EXERCISES 100

typedef struct {
    char name[50];
    int reps;
    int sets;
} Exercise;

typedef struct {
    char name[100];
    int duration;
    int calories;
} Workout;

typedef struct {
    char name[100];
    int num_workouts;
    Workout workouts[MAX_WORKOUTS];
} ExercisePlan;

void add_exercise(ExercisePlan* plan, char* name, int reps, int sets) {
    Exercise exercise = {.name = name,.reps = reps,.sets = sets };
    plan->workouts[plan->num_workouts++] = (Workout) {.name = name,.duration = reps * sets,.calories = reps * sets * 5 };
}

void print_workout(Workout workout) {
    printf("Name: %s\n", workout.name);
    printf("Duration: %d minutes\n", workout.duration);
    printf("Calories burned: %d\n", workout.calories);
}

void print_exercise_plan(ExercisePlan plan) {
    printf("Exercise Plan:\n");
    for (int i = 0; i < plan.num_workouts; i++) {
        printf("Workout %d:\n", i+1);
        print_workout(plan.workouts[i]);
    }
}

int main() {
    ExercisePlan plan = { 0 };

    add_exercise(&plan, "Push-ups", 10, 3);
    add_exercise(&plan, "Squats", 15, 3);
    add_exercise(&plan, "Crunches", 20, 3);

    print_exercise_plan(plan);

    return 0;
}