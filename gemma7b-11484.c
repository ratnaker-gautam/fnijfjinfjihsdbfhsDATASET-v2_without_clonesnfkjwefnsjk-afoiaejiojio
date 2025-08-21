//Gemma-7B DATASET v1.0 Category: Fitness Tracker ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORKOUTS 10
#define MAX_EXERCISES 20

typedef struct Workout {
    char name[20];
    int sets;
    int reps;
    int rest;
} Workout;

Workout workouts[MAX_WORKOUTS];

void display_menu() {
    printf("\nWelcome to the C Fitness Tracker!\n");
    printf("1. Create New Workout\n");
    printf("2. View Workouts\n");
    printf("3. Edit Workout\n");
    printf("4. Delete Workout\n");
    printf("5. Exit\n");

    printf("Please select an option: ");
}

int main() {
    int choice;

    // Initialize the workouts array
    for (int i = 0; i < MAX_WORKOUTS; i++) {
        workouts[i].name[0] = '\0';
        workouts[i].sets = 0;
        workouts[i].reps = 0;
        workouts[i].rest = 0;
    }

    // Main loop
    while (1) {
        display_menu();
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                create_workout();
                break;
            case 2:
                view_workouts();
                break;
            case 3:
                edit_workout();
                break;
            case 4:
                delete_workout();
                break;
            case 5:
                exit(0);
            default:
                printf("Invalid selection.\n");
        }
    }

    return 0;
}

void create_workout() {
    // Get the workout name, sets, reps, and rest
    printf("Enter the workout name: ");
    scanf("%s", workouts[MAX_WORKOUTS - 1].name);

    printf("Enter the number of sets: ");
    scanf("%d", &workouts[MAX_WORKOUTS - 1].sets);

    printf("Enter the number of reps: ");
    scanf("%d", &workouts[MAX_WORKOUTS - 1].reps);

    printf("Enter the rest time (in seconds): ");
    scanf("%d", &workouts[MAX_WORKOUTS - 1].rest);
}

void view_workouts() {
    // Print all workouts
    for (int i = 0; i < MAX_WORKOUTS; i++) {
        if (workouts[i].name[0] != '\0') {
            printf("%s\n", workouts[i].name);
            printf("Sets: %d\n", workouts[i].sets);
            printf("Reps: %d\n", workouts[i].reps);
            printf("Rest: %d seconds\n", workouts[i].rest);
            printf("\n");
        }
    }
}

void edit_workout() {
    // Get the name of the workout to edit
    char workout_name[20];
    printf("Enter the name of the workout to edit: ");
    scanf("%s", workout_name);

    // Find the workout to edit
    int i = 0;
    for (i = 0; i < MAX_WORKOUTS; i++) {
        if (strcmp(workouts[i].name, workout_name) == 0) {
            break;
        }
    }

    // If the workout was found, edit it
    if (i != MAX_WORKOUTS) {
        // Get the new workout name, sets, reps, and rest
        printf("Enter the new workout name: ");
        scanf("%s", workouts[i].name);

        printf("Enter the number of new sets: ");
        scanf("%d", &workouts[i].sets);

        printf("Enter the number of new reps: ");
        scanf("%d", &workouts[i].reps);

        printf("Enter the new rest time (in seconds): ");
        scanf("%d", &workouts[i].rest);
    } else {
        printf("Workout not found.\n");
    }
}

void delete_workout() {
    // Get the name of the workout to delete
    char workout_name[20];
    printf("Enter the name of the workout to delete: ");
    scanf("%s", workout_name);

    // Find the workout to delete
    int i = 0;
    for (i = 0; i < MAX_WORKOUTS; i++) {
        if (strcmp(workouts[i].name, workout_name) == 0) {
            break;
        }
    }

    // If the workout was found, delete it
    if (i != MAX_WORKOUTS) {
        // Set the workout name to null
        workouts[i].name[0] = '\0';
    } else {
        printf("Workout not found.\n");
    }
}