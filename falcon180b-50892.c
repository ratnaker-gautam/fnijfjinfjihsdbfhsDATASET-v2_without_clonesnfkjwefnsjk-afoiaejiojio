//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORKOUTS 100
#define MAX_TIME 1000

typedef struct {
    char name[50];
    int duration;
    int calories;
} workout;

int main() {
    int i, j, choice, num_workouts = 0;
    char input[100];
    workout workouts[MAX_WORKOUTS];
    time_t start_time, end_time;

    // initialize workouts array
    for (i = 0; i < MAX_WORKOUTS; i++) {
        workouts[i].duration = 0;
        workouts[i].calories = 0;
    }

    // main loop
    while (1) {
        printf("\nFitness Tracker Menu:\n");
        printf("1. Add workout\n2. View workouts\n3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            printf("Enter workout name: ");
            scanf("%s", input);

            for (i = 0; i < num_workouts; i++) {
                if (strcmp(workouts[i].name, input) == 0) {
                    printf("Workout already exists.\n");
                    break;
                }
            }

            if (i == num_workouts) {
                num_workouts++;
                strcpy(workouts[num_workouts - 1].name, input);
                printf("Workout added.\n");
            }

            break;

        case 2:
            if (num_workouts == 0) {
                printf("No workouts added.\n");
            } else {
                printf("\nWorkout List:\n");
                for (i = 0; i < num_workouts; i++) {
                    printf("%s\n", workouts[i].name);
                }
            }

            break;

        case 3:
            exit(0);

        default:
            printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}