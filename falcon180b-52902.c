//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_WORKOUTS 100 // Maximum number of workouts that can be tracked

// Struct to hold data for each workout
typedef struct {
    char name[50]; // Name of the workout
    int duration; // Duration of the workout in seconds
    int caloriesBurned; // Calories burned during the workout
} Workout;

// Function to calculate calories burned based on duration and intensity
int calculateCaloriesBurned(int duration, int intensity) {
    return (intensity * duration) / 100;
}

int main() {
    int choice;
    char input[100];
    int numWorkouts = 0;
    Workout workouts[MAX_WORKOUTS];

    // Initialize the workouts array
    for (int i = 0; i < MAX_WORKOUTS; i++) {
        workouts[i].caloriesBurned = 0;
    }

    while (1) {
        printf("Fitness Tracker\n");
        printf("1. Add a workout\n");
        printf("2. View workout history\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            printf("Enter the name of the workout: ");
            scanf("%s", input);
            printf("Enter the duration of the workout in seconds: ");
            scanf("%d", &workouts[numWorkouts].duration);
            workouts[numWorkouts].caloriesBurned = calculateCaloriesBurned(workouts[numWorkouts].duration, 5); // Assuming moderate intensity (5)
            numWorkouts++;
            printf("Workout added successfully!\n");
            break;
        case 2:
            printf("Workout History:\n");
            for (int i = 0; i < numWorkouts; i++) {
                printf("%s - %d seconds - %d calories burned\n", workouts[i].name, workouts[i].duration, workouts[i].caloriesBurned);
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