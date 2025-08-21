//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORKOUTS 50
#define MAX_EXERCISES 10
#define MAX_REPS 100
#define MAX_DURATION 1000

typedef struct {
    char name[100];
    int reps;
    int duration;
} Exercise;

typedef struct {
    char name[100];
    Exercise exercises[MAX_EXERCISES];
    int numExercises;
} Workout;

void addExercise(Workout* workout) {
    char exerciseName[100];
    printf("Enter exercise name: ");
    scanf("%s", exerciseName);

    int i;
    for (i = 0; i < workout->numExercises; i++) {
        if (strcmp(workout->exercises[i].name, exerciseName) == 0) {
            printf("Exercise already exists.\n");
            return;
        }
    }

    if (workout->numExercises >= MAX_EXERCISES) {
        printf("Maximum number of exercises reached.\n");
        return;
    }

    workout->exercises[workout->numExercises].reps = 0;
    workout->exercises[workout->numExercises].duration = 0;
    strcpy(workout->exercises[workout->numExercises].name, exerciseName);
    workout->numExercises++;
}

void removeExercise(Workout* workout) {
    char exerciseName[100];
    printf("Enter exercise name: ");
    scanf("%s", exerciseName);

    int i;
    for (i = 0; i < workout->numExercises; i++) {
        if (strcmp(workout->exercises[i].name, exerciseName) == 0) {
            workout->numExercises--;
            for (int j = i; j < workout->numExercises; j++) {
                workout->exercises[j] = workout->exercises[j+1];
            }
            return;
        }
    }

    printf("Exercise not found.\n");
}

void startWorkout(Workout* workout) {
    int i;
    for (i = 0; i < workout->numExercises; i++) {
        printf("Enter reps for %s: ", workout->exercises[i].name);
        scanf("%d", &workout->exercises[i].reps);
    }

    printf("Enter duration of workout (in seconds): ");
    scanf("%d", &workout->exercises[0].duration);
}

void printWorkout(Workout* workout) {
    printf("Workout:\n");
    printf("Name: %s\n", workout->name);
    printf("Exercises:\n");

    int i;
    for (i = 0; i < workout->numExercises; i++) {
        printf("%s: %d reps, %d seconds\n", workout->exercises[i].name, workout->exercises[i].reps, workout->exercises[i].duration);
    }
}

int main() {
    Workout workout;
    strcpy(workout.name, "My Workout");

    int choice;
    do {
        printf("1. Add exercise\n");
        printf("2. Remove exercise\n");
        printf("3. Start workout\n");
        printf("4. Print workout\n");
        printf("5. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addExercise(&workout);
                break;
            case 2:
                removeExercise(&workout);
                break;
            case 3:
                startWorkout(&workout);
                break;
            case 4:
                printWorkout(&workout);
                break;
            case 5:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    } while (choice!= 5);

    return 0;
}