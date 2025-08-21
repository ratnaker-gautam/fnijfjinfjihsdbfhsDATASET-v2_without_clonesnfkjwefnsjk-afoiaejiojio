//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORKOUTS 10
#define MAX_STEPS 10000

struct Workout {
    char name[50];
    int steps;
};

void addWorkout(struct Workout *workouts, int numWorkouts, char *name, int steps) {
    if (numWorkouts == MAX_WORKOUTS) {
        printf("Cannot add more than %d workouts.\n", MAX_WORKOUTS);
        return;
    }

    strcpy(workouts[numWorkouts].name, name);
    workouts[numWorkouts].steps = steps;
    numWorkouts++;
}

void printWorkouts(struct Workout *workouts, int numWorkouts) {
    printf("Workouts:\n");
    for (int i = 0; i < numWorkouts; i++) {
        printf("%s - %d steps\n", workouts[i].name, workouts[i].steps);
    }
}

int main() {
    struct Workout workouts[MAX_WORKOUTS];
    int numWorkouts = 0;

    while (1) {
        int choice;
        printf("1. Add workout\n2. Print workouts\n3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                char name[50];
                int steps;
                printf("Enter workout name: ");
                scanf("%s", name);
                printf("Enter number of steps: ");
                scanf("%d", &steps);
                addWorkout(workouts, numWorkouts, name, steps);
                break;
            case 2:
                printWorkouts(workouts, numWorkouts);
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}