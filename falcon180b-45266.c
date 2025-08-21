//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORKOUTS 100
#define MAX_EXERCISES 100
#define MAX_SETS 100

typedef struct {
    char name[50];
    int reps;
    int sets;
} Exercise;

typedef struct {
    char name[50];
    Exercise *exercises;
    int num_exercises;
} Workout;

Workout workouts[MAX_WORKOUTS];
int num_workouts = 0;

void add_workout() {
    char name[50];
    printf("Enter workout name: ");
    scanf("%s", name);

    Workout *workout = &workouts[num_workouts];
    strcpy(workout->name, name);
    workout->num_exercises = 0;
    workout->exercises = malloc(MAX_EXERCISES * sizeof(Exercise));

    num_workouts++;
}

void add_exercise(int workout_index) {
    char name[50];
    int reps, sets;

    printf("Enter exercise name: ");
    scanf("%s", name);

    printf("Enter reps: ");
    scanf("%d", &reps);

    printf("Enter sets: ");
    scanf("%d", &sets);

    Exercise *exercise = &workouts[workout_index].exercises[workouts[workout_index].num_exercises];
    strcpy(exercise->name, name);
    exercise->reps = reps;
    exercise->sets = sets;

    workouts[workout_index].num_exercises++;
}

void view_workout(int workout_index) {
    printf("Workout: %s\n", workouts[workout_index].name);

    for (int i = 0; i < workouts[workout_index].num_exercises; i++) {
        Exercise *exercise = &workouts[workout_index].exercises[i];
        printf("- %s: %d reps x %d sets\n", exercise->name, exercise->reps, exercise->sets);
    }
}

int main() {
    add_workout();
    add_workout();

    int choice;
    do {
        printf("1. Add workout\n2. Add exercise\n3. View workout\n4. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            add_workout();
            break;
        case 2:
            int workout_index;
            printf("Enter workout index: ");
            scanf("%d", &workout_index);

            add_exercise(workout_index);
            break;
        case 3:
            printf("Enter workout index: ");
            scanf("%d", &choice);

            view_workout(choice);
            break;
        case 4:
            exit(0);
        default:
            printf("Invalid choice\n");
        }
    } while (1);

    return 0;
}