//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define MAX_WORKOUTS 100
#define MAX_WORKOUT_NAME_LENGTH 50
#define MAX_WORKOUT_DURATION 24*60*60

typedef struct {
    char name[MAX_WORKOUT_NAME_LENGTH];
    time_t duration;
} workout_t;

workout_t workouts[MAX_WORKOUTS];
int num_workouts = 0;

void add_workout() {
    char input_name[MAX_WORKOUT_NAME_LENGTH];
    time_t input_duration;

    printf("Enter workout name: ");
    scanf("%s", input_name);

    printf("Enter workout duration (in seconds): ");
    scanf("%ld", &input_duration);

    if (num_workouts >= MAX_WORKOUTS) {
        printf("Error: Maximum number of workouts reached.\n");
        return;
    }

    strncpy(workouts[num_workouts].name, input_name, MAX_WORKOUT_NAME_LENGTH);
    workouts[num_workouts].duration = input_duration;

    num_workouts++;
}

void display_workouts() {
    printf("Workout Name\tDuration\n");
    for (int i = 0; i < num_workouts; i++) {
        printf("%s\t%ld\n", workouts[i].name, workouts[i].duration);
    }
}

int main() {
    srand(time(NULL));

    printf("Welcome to the C Fitness Tracker!\n");

    while (true) {
        int choice = rand() % 3;

        switch (choice) {
            case 0:
                printf("You did a great job today! Keep it up!\n");
                break;
            case 1:
                printf("You could have done better today. Try harder next time.\n");
                break;
            case 2:
                printf("You nailed it today! Congratulations!\n");
                break;
            default:
                printf("Invalid choice.\n");
        }

        printf("\n");
    }

    return 0;
}