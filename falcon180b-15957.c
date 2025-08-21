//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_EXERCISES 10
#define MAX_WORKOUTS 100
#define MAX_DAYS 365
#define MAX_TIME 24*60*60 // 1 day in seconds

typedef struct {
    char name[50];
    int duration; // in seconds
} exercise;

typedef struct {
    char name[50];
    int num_exercises;
    exercise exercises[MAX_EXERCISES];
} workout;

typedef struct {
    char name[50];
    int num_workouts;
    workout workouts[MAX_WORKOUTS];
} fitness_plan;

void add_exercise(workout *workout, int index, char *name, int duration) {
    strcpy(workout->exercises[index].name, name);
    workout->exercises[index].duration = duration;
}

void print_workout(workout *workout) {
    printf("Workout: %s\n", workout->name);
    for (int i = 0; i < workout->num_exercises; i++) {
        printf("- %s (%d seconds)\n", workout->exercises[i].name, workout->exercises[i].duration);
    }
}

void add_workout(fitness_plan *plan, int index, char *name, int num_exercises) {
    strcpy(plan->workouts[index].name, name);
    plan->workouts[index].num_exercises = num_exercises;
}

void print_fitness_plan(fitness_plan *plan) {
    printf("Fitness Plan:\n");
    for (int i = 0; i < plan->num_workouts; i++) {
        printf("Workout %d: %s\n", i+1, plan->workouts[i].name);
        print_workout(&plan->workouts[i]);
    }
}

int main() {
    srand(time(NULL));

    fitness_plan plan;
    plan.num_workouts = 0;

    char input[100];
    while (1) {
        printf("Enter command (add_workout, print_fitness_plan, quit): ");
        scanf("%s", input);

        if (strcmp(input, "add_workout") == 0) {
            char name[50];
            int num_exercises;
            printf("Enter workout name: ");
            scanf("%s", name);
            printf("Enter number of exercises: ");
            scanf("%d", &num_exercises);

            add_workout(&plan, plan.num_workouts, name, num_exercises);
            plan.num_workouts++;

            printf("Workout added!\n");
        } else if (strcmp(input, "print_fitness_plan") == 0) {
            print_fitness_plan(&plan);
        } else if (strcmp(input, "quit") == 0) {
            break;
        } else {
            printf("Invalid command.\n");
        }
    }

    return 0;
}