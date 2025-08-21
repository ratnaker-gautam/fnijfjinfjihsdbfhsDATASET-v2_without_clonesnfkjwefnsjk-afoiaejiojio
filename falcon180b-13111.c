//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORKOUT_TYPES 10 // Maximum number of workout types
#define MAX_WORKOUTS 100 // Maximum number of workouts
#define MAX_WORKOUT_DURATION 1000 // Maximum duration of a workout in seconds
#define MAX_WORKOUT_DISTANCE 1000 // Maximum distance of a workout in meters
#define MAX_WORKOUT_CALORIES 1000 // Maximum calories burned in a workout

typedef struct {
    char name[50];
    int duration;
    int distance;
    int calories;
} Workout;

int main() {
    int choice;
    int numWorkoutTypes = 0;
    char workoutTypeNames[MAX_WORKOUT_TYPES][50];
    int numWorkouts = 0;
    Workout workouts[MAX_WORKOUTS];
    time_t startTime, endTime; // Used for calculating duration of workout
    int i, j;

    // Initialize workout type names
    strcpy(workoutTypeNames[numWorkoutTypes++], "Running");
    strcpy(workoutTypeNames[numWorkoutTypes++], "Cycling");
    strcpy(workoutTypeNames[numWorkoutTypes++], "Swimming");
    strcpy(workoutTypeNames[numWorkoutTypes++], "Weightlifting");
    strcpy(workoutTypeNames[numWorkoutTypes++], "Yoga");

    while (1) {
        printf("\nWelcome to the Fitness Tracker!\n");
        printf("1. Add a workout\n");
        printf("2. View workouts\n");
        printf("3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter the type of workout (1-%d): ", numWorkoutTypes);
                scanf("%d", &i);
                if (i >= 1 && i <= numWorkoutTypes) {
                    printf("Enter the duration of the workout (in seconds): ");
                    scanf("%d", &workouts[numWorkouts].duration);
                    printf("Enter the distance of the workout (in meters): ");
                    scanf("%d", &workouts[numWorkouts].distance);
                    printf("Enter the calories burned during the workout: ");
                    scanf("%d", &workouts[numWorkouts].calories);
                    strcpy(workouts[numWorkouts].name, workoutTypeNames[i-1]);
                    numWorkouts++;
                } else {
                    printf("Invalid workout type.\n");
                }
                break;
            case 2:
                printf("\nWorkout history:\n");
                for (i = 0; i < numWorkouts; i++) {
                    printf("Workout %d: %s\n", i+1, workouts[i].name);
                    printf("Duration: %d seconds\n", workouts[i].duration);
                    printf("Distance: %d meters\n", workouts[i].distance);
                    printf("Calories burned: %d\n\n", workouts[i].calories);
                }
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}