//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORKOUTS 10
#define MAX_STEPS 100000

typedef struct {
    char name[50];
    int duration;
    int steps;
} Workout;

void addWorkout(Workout workouts[], int numWorkouts, char* name, int duration, int steps) {
    if (numWorkouts >= MAX_WORKOUTS) {
        printf("Cannot add more than %d workouts.\n", MAX_WORKOUTS);
        return;
    }

    strcpy(workouts[numWorkouts].name, name);
    workouts[numWorkouts].duration = duration;
    workouts[numWorkouts].steps = steps;
    numWorkouts++;
}

void printWorkouts(Workout workouts[], int numWorkouts) {
    printf("Name\tDuration (seconds)\tSteps\n");
    for (int i = 0; i < numWorkouts; i++) {
        printf("%s\t%d\t%d\n", workouts[i].name, workouts[i].duration, workouts[i].steps);
    }
}

int main() {
    srand(time(NULL));

    Workout workouts[MAX_WORKOUTS];
    int numWorkouts = 0;

    while (1) {
        int choice;
        printf("1. Add workout\n2. Print workouts\n3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                // Add workout
                char name[50];
                int duration, steps;
                printf("Enter workout name: ");
                scanf("%s", name);
                printf("Enter workout duration (in seconds): ");
                scanf("%d", &duration);
                printf("Enter number of steps: ");
                scanf("%d", &steps);

                addWorkout(workouts, numWorkouts, name, duration, steps);
                break;

            case 2:
                // Print workouts
                printWorkouts(workouts, numWorkouts);
                break;

            case 3:
                // Exit
                return 0;

            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}