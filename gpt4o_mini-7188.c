//GPT-4o-mini DATASET v1.0 Category: Fitness Tracker ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORKOUTS 100
#define MAX_NAME_LEN 50

typedef struct {
    char name[MAX_NAME_LEN];
    int caloriesBurned;
    float duration; // in hours
} Workout;

typedef struct {
    char userName[MAX_NAME_LEN];
    int totalCaloriesBurned;
    float totalDuration; // in hours
    Workout workouts[MAX_WORKOUTS];
    int workoutCount;
} FitnessTracker;

void initializeTracker(FitnessTracker *tracker, const char *userName) {
    strncpy(tracker->userName, userName, MAX_NAME_LEN);
    tracker->totalCaloriesBurned = 0;
    tracker->totalDuration = 0.0;
    tracker->workoutCount = 0;
}

void addWorkout(FitnessTracker *tracker, const char *name, int calories, float duration) {
    if (tracker->workoutCount < MAX_WORKOUTS) {
        Workout *workout = &tracker->workouts[tracker->workoutCount];
        strncpy(workout->name, name, MAX_NAME_LEN);
        workout->caloriesBurned = calories;
        workout->duration = duration;
        
        tracker->totalCaloriesBurned += calories;
        tracker->totalDuration += duration;
        tracker->workoutCount++;
        
        printf("Workout '%s' added successfully!\n", name);
    } else {
        printf("Workout limit reached. Cannot add more workouts.\n");
    }
}

void displayReport(const FitnessTracker *tracker) {
    printf("\n--- Fitness Tracker Report for %s ---\n", tracker->userName);
    printf("Total Workouts: %d\n", tracker->workoutCount);
    printf("Total Calories Burned: %d\n", tracker->totalCaloriesBurned);
    printf("Total Duration: %.2f hours\n", tracker->totalDuration);
    
    printf("\nWorkout Details:\n");
    for (int i = 0; i < tracker->workoutCount; i++) {
        Workout *workout = &tracker->workouts[i];
        printf(" %d. %s - %d calories - %.2f hours\n", 
               i + 1, workout->name, workout->caloriesBurned, workout->duration);
    }

    printf("------------------------------------\n");
}

int main() {
    FitnessTracker myTracker;
    char userName[MAX_NAME_LEN];
    
    printf("Welcome to the Fitness Tracker!\n");
    printf("Enter your name: ");
    fgets(userName, MAX_NAME_LEN, stdin);
    userName[strcspn(userName, "\n")] = 0; // Remove newline character
    
    initializeTracker(&myTracker, userName);
    
    int choice;
    do {
        printf("\nMenu:\n");
        printf("1. Add Workout\n");
        printf("2. Display Report\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1: {
                char workoutName[MAX_NAME_LEN];
                int calories;
                float duration;

                printf("Enter workout name: ");
                getchar(); // Clear newline left by previous scanf
                fgets(workoutName, MAX_NAME_LEN, stdin);
                workoutName[strcspn(workoutName, "\n")] = 0; // Remove newline character
                
                printf("Enter calories burned: ");
                scanf("%d", &calories);
                
                printf("Enter duration (in hours): ");
                scanf("%f", &duration);
                
                addWorkout(&myTracker, workoutName, calories, duration);
                break;
            }
            case 2:
                displayReport(&myTracker);
                break;
            case 3:
                printf("Thank you for using the Fitness Tracker. Goodbye!\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 3);
    
    return 0;
}