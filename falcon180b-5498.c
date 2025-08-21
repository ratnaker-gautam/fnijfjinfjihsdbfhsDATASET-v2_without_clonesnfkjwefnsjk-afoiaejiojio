//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

#define MAX_STR_LEN 100
#define MAX_WORKOUTS 20

typedef struct {
    char name[MAX_STR_LEN];
    int duration;
    int calories;
    int heart_rate;
    time_t timestamp;
} Workout;

void add_workout(Workout *workouts, int count, char *name, int duration, int calories, int heart_rate) {
    if (count >= MAX_WORKOUTS) {
        printf("Error: Maximum number of workouts reached.\n");
        return;
    }

    strcpy(workouts[count].name, name);
    workouts[count].duration = duration;
    workouts[count].calories = calories;
    workouts[count].heart_rate = heart_rate;

    time(&workouts[count].timestamp);

    printf("Workout added: %s\n", name);
}

void display_workouts(Workout *workouts, int count) {
    printf("\nWorkout History:\n");
    printf("--------------------\n");

    for (int i = 0; i < count; i++) {
        printf("%-20s %d min %d cal %d bpm %s\n", workouts[i].name, workouts[i].duration / 60, workouts[i].calories, workouts[i].heart_rate, ctime(&workouts[i].timestamp));
    }
}

int main() {
    Workout workouts[MAX_WORKOUTS];
    int count = 0;

    while (1) {
        printf("\nFitness Tracker\n");
        printf("--------------------\n");

        printf("1. Add Workout\n");
        printf("2. Display Workout History\n");
        printf("3. Exit\n");

        int choice;
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            char name[MAX_STR_LEN];
            int duration, calories, heart_rate;

            printf("Enter workout name: ");
            scanf("%s", name);

            printf("Enter workout duration (in minutes): ");
            scanf("%d", &duration);

            printf("Enter calories burned: ");
            scanf("%d", &calories);

            printf("Enter heart rate (in bpm): ");
            scanf("%d", &heart_rate);

            add_workout(workouts, count, name, duration, calories, heart_rate);
            break;

        case 2:
            display_workouts(workouts, count);
            break;

        case 3:
            exit(0);

        default:
            printf("Invalid choice.\n");
        }
    }

    return 0;
}