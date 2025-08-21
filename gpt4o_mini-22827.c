//GPT-4o-mini DATASET v1.0 Category: Fitness Tracker ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DAYS 7
#define NAME_LEN 50

typedef struct {
    int steps;
    float calories;
    float waterIntake; // in liters
} DailyActivity;

typedef struct {
    char name[NAME_LEN];
    DailyActivity activities[MAX_DAYS];
} FitnessTracker;

void initializeTracker(FitnessTracker *tracker, const char *name) {
    strncpy(tracker->name, name, NAME_LEN);
    for (int i = 0; i < MAX_DAYS; i++) {
        tracker->activities[i].steps = 0;
        tracker->activities[i].calories = 0.0f;
        tracker->activities[i].waterIntake = 0.0f;
    }
}

void recordActivity(FitnessTracker *tracker, int day, int steps, float calories, float waterIntake) {
    if (day < 0 || day >= MAX_DAYS) {
        printf("Invalid day. Please enter a day between 0 and %d.\n", MAX_DAYS - 1);
        return;
    }
    tracker->activities[day].steps += steps;
    tracker->activities[day].calories += calories;
    tracker->activities[day].waterIntake += waterIntake;
}

void displaySummary(FitnessTracker *tracker) {
    printf("Fitness Tracker Summary for %s:\n", tracker->name);
    printf("------------------------------------------------\n");
    printf("Day\tSteps\tCalories\tWater Intake (L)\n");
    printf("------------------------------------------------\n");
    
    for (int i = 0; i < MAX_DAYS; i++) {
        printf("%d\t%d\t%.2f\t\t%.2f\n", i, tracker->activities[i].steps, 
            tracker->activities[i].calories, tracker->activities[i].waterIntake);
    }
    
    printf("------------------------------------------------\n");
}

void displayTotalStats(FitnessTracker *tracker) {
    int totalSteps = 0;
    float totalCalories = 0.0f;
    float totalWater = 0.0f;

    for (int i = 0; i < MAX_DAYS; i++) {
        totalSteps += tracker->activities[i].steps;
        totalCalories += tracker->activities[i].calories;
        totalWater += tracker->activities[i].waterIntake;
    }

    printf("Total for the week:\n");
    printf("------------------------------------------------\n");
    printf("Total Steps: %d\n", totalSteps);
    printf("Total Calories Burned: %.2f\n", totalCalories);
    printf("Total Water Intake: %.2f L\n", totalWater);
    printf("------------------------------------------------\n");
}

int main() {
    FitnessTracker myTracker;

    // Initialize the tracker with the user's name
    initializeTracker(&myTracker, "John Doe");

    int day, steps;
    float calories, waterIntake;
    char continueInput;

    // Main loop to record activities
    do {
        printf("Enter the day of the week (0 for Sunday, 1 for Monday, ..., 6 for Saturday): ");
        scanf("%d", &day);
        
        printf("Enter steps taken: ");
        scanf("%d", &steps);
        
        printf("Enter calories burned: ");
        scanf("%f", &calories);
        
        printf("Enter water intake (in liters): ");
        scanf("%f", &waterIntake);
        
        recordActivity(&myTracker, day, steps, calories, waterIntake);

        printf("Do you want to record more activities? (y/n): ");
        scanf(" %c", &continueInput);
        
    } while (continueInput == 'y' || continueInput == 'Y');

    displaySummary(&myTracker);
    displayTotalStats(&myTracker);

    return 0;
}