//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_EXERCISES 100
#define MAX_STEPS 10000
#define MAX_DISTANCE 10000
#define MAX_CALORIES 10000
#define MAX_HEARTRATE 200

typedef struct {
    char name[50];
    int steps;
    int distance;
    int calories;
    int heartrate;
} Exercise;

Exercise exercises[MAX_EXERCISES];

int numExercises = 0;

void addExercise(char* name, int steps, int distance, int calories, int heartrate) {
    if (numExercises == MAX_EXERCISES) {
        printf("Cannot add more exercises. Max limit reached.\n");
        return;
    }

    strcpy(exercises[numExercises].name, name);
    exercises[numExercises].steps = steps;
    exercises[numExercises].distance = distance;
    exercises[numExercises].calories = calories;
    exercises[numExercises].heartrate = heartrate;

    numExercises++;
}

void displayExercises() {
    printf("\nExercise Log:\n");
    for (int i = 0; i < numExercises; i++) {
        printf("\nExercise %d:\n", i+1);
        printf("Name: %s\n", exercises[i].name);
        printf("Steps: %d\n", exercises[i].steps);
        printf("Distance: %d meters\n", exercises[i].distance);
        printf("Calories burned: %d\n", exercises[i].calories);
        printf("Average heart rate: %d bpm\n\n", exercises[i].heartrate);
    }
}

int main() {
    int choice;

    printf("\nWelcome to the Fitness Tracker!\n\n");

    while(1) {
        printf("\n1. Add exercise\n2. Display exercise log\n3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                char name[50];
                int steps, distance, calories, heartrate;

                printf("\nEnter exercise name: ");
                scanf("%s", name);

                printf("\nEnter number of steps: ");
                scanf("%d", &steps);

                printf("\nEnter distance in meters: ");
                scanf("%d", &distance);

                printf("\nEnter calories burned: ");
                scanf("%d", &calories);

                printf("\nEnter average heart rate (bpm): ");
                scanf("%d", &heartrate);

                addExercise(name, steps, distance, calories, heartrate);
                break;

            case 2:
                displayExercises();
                break;

            case 3:
                exit(0);

            default:
                printf("\nInvalid choice. Try again.\n");
        }
    }

    return 0;
}