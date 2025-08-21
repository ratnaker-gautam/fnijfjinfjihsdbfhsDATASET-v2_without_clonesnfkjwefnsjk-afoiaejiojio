//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_EXERCISES 10
#define MAX_WORKOUTS 100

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

int main() {
    int choice, num_workouts = 0;
    char input[100];
    Workout workouts[MAX_WORKOUTS];

    // Initialize workouts array
    for (int i = 0; i < MAX_WORKOUTS; i++) {
        workouts[i].num_exercises = 0;
    }

    // Main loop
    while (1) {
        printf("Fitness Tracker\n");
        printf("1. Add workout\n");
        printf("2. View workouts\n");
        printf("3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                // Add workout
                printf("Enter workout name: ");
                scanf("%s", input);
                for (int i = 0; i < num_workouts; i++) {
                    if (strcmp(workouts[i].name, input) == 0) {
                        printf("Workout already exists.\n");
                        break;
                    }
                }
                if (num_workouts >= MAX_WORKOUTS) {
                    printf("Maximum number of workouts reached.\n");
                } else {
                    workouts[num_workouts].num_exercises = 0;
                    strcpy(workouts[num_workouts].name, input);
                    num_workouts++;
                    printf("Workout added.\n");
                }
                break;
            case 2:
                // View workouts
                printf("Workouts:\n");
                for (int i = 0; i < num_workouts; i++) {
                    printf("%s\n", workouts[i].name);
                }
                break;
            case 3:
                // Exit
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}