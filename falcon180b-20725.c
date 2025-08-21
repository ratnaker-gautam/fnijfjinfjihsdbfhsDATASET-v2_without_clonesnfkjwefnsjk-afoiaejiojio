//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: calm
#include <stdio.h>
#include <stdlib.h>

#define MAX_WORKOUTS 100
#define MAX_EXERCISES 100
#define MAX_REPS 100
#define MAX_SETS 100
#define MAX_DURATION 100

struct workout {
    char name[50];
    int exercises;
    int reps[MAX_EXERCISES];
    int sets[MAX_EXERCISES];
    int duration;
};

struct exercise {
    char name[50];
    int reps;
    int sets;
};

int main() {
    int choice, i, j;
    char input[50];
    struct workout workouts[MAX_WORKOUTS];
    struct exercise exercises[MAX_EXERCISES];

    for (i = 0; i < MAX_WORKOUTS; i++) {
        workouts[i].exercises = 0;
        workouts[i].duration = 0;
    }

    while (1) {
        printf("\nFitness Tracker\n");
        printf("1. Add Workout\n");
        printf("2. Add Exercise\n");
        printf("3. View Workouts\n");
        printf("4. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            printf("Enter workout name: ");
            scanf("%s", input);

            for (i = 0; i < MAX_WORKOUTS; i++) {
                if (workouts[i].name[0] == '\0') {
                    strcpy(workouts[i].name, input);
                    printf("Workout added!\n");
                    break;
                }
            }

            if (i == MAX_WORKOUTS) {
                printf("Cannot add more workouts.\n");
            }

            break;

        case 2:
            printf("Enter exercise name: ");
            scanf("%s", input);

            for (i = 0; i < MAX_EXERCISES; i++) {
                if (exercises[i].name[0] == '\0') {
                    strcpy(exercises[i].name, input);
                    printf("Exercise added!\n");
                    break;
                }
            }

            if (i == MAX_EXERCISES) {
                printf("Cannot add more exercises.\n");
            }

            break;

        case 3:
            printf("\nWorkouts:\n");

            for (i = 0; i < MAX_WORKOUTS; i++) {
                if (workouts[i].name[0]!= '\0') {
                    printf("%s\n", workouts[i].name);
                }
            }

            break;

        case 4:
            exit(0);

        default:
            printf("Invalid choice.\n");
        }
    }

    return 0;
}