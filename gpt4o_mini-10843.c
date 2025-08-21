//GPT-4o-mini DATASET v1.0 Category: Fitness Tracker ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to hold fitness data
typedef struct {
    char name[50];
    int steps;
    int calories;
    float distance; // in kilometers
} FitnessTracker;

// Function prototypes
void initializeTracker(FitnessTracker *tracker, const char *name);
void logSteps(FitnessTracker *tracker, int steps);
void logCalories(FitnessTracker *tracker, int calories);
void logDistance(FitnessTracker *tracker, float distance);
void displaySummary(FitnessTracker *tracker);
float calculateAverageCalories(FitnessTracker *tracker, int days);

int main() {
    // Turing's Enigma, a curious fitness tracker!
    FitnessTracker myFitness;
    char name[50];
    int choice, steps, calories;
    float distance;

    // User initialization
    printf("Enter your name for the Fitness Tracker: ");
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = 0; // Strip newline character
    initializeTracker(&myFitness, name);

    do {
        printf("\nFitness Tracker Menu:\n");
        printf("1. Log Steps\n");
        printf("2. Log Calories\n");
        printf("3. Log Distance\n");
        printf("4. Display Summary\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter number of steps: ");
                scanf("%d", &steps);
                logSteps(&myFitness, steps);
                break;
            case 2:
                printf("Enter calories burned: ");
                scanf("%d", &calories);
                logCalories(&myFitness, calories);
                break;
            case 3:
                printf("Enter distance covered (in km): ");
                scanf("%f", &distance);
                logDistance(&myFitness, distance);
                break;
            case 4:
                displaySummary(&myFitness);
                break;
            case 5:
                printf("Exiting the Fitness Tracker. Stay Fit!\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 5);

    return 0;
}

// Function implementations
void initializeTracker(FitnessTracker *tracker, const char *name) {
    strncpy(tracker->name, name, sizeof(tracker->name) - 1);
    tracker->steps = 0;
    tracker->calories = 0;
    tracker->distance = 0.0;
    printf("Welcome to the Fitness Tracker, %s!\n", tracker->name);
}

void logSteps(FitnessTracker *tracker, int steps) {
    if (steps < 0) {
        printf("Steps cannot be negative!\n");
        return;
    }
    tracker->steps += steps;
    printf("Logged %d steps. Total steps: %d\n", steps, tracker->steps);
}

void logCalories(FitnessTracker *tracker, int calories) {
    if (calories < 0) {
        printf("Calories cannot be negative!\n");
        return;
    }
    tracker->calories += calories;
    printf("Logged %d calories. Total calories burned: %d\n", calories, tracker->calories);
}

void logDistance(FitnessTracker *tracker, float distance) {
    if (distance < 0) {
        printf("Distance cannot be negative!\n");
        return;
    }
    tracker->distance += distance;
    printf("Logged %.2f km. Total distance: %.2f km\n", distance, tracker->distance);
}

void displaySummary(FitnessTracker *tracker) {
    printf("\n===== Summary for %s =====\n", tracker->name);
    printf("Total Steps: %d\n", tracker->steps);
    printf("Total Calories Burned: %d\n", tracker->calories);
    printf("Total Distance Covered: %.2f km\n", tracker->distance);
    printf("===========================\n");
}

float calculateAverageCalories(FitnessTracker *tracker, int days) {
    if (days <= 0) {
        printf("Days cannot be less than or equal to zero.\n");
        return 0.0;
    }
    return (float)tracker->calories / days;
}