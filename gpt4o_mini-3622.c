//GPT-4o-mini DATASET v1.0 Category: Fitness Tracker ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to hold the user's fitness data
typedef struct {
    char name[50];
    int age;
    float weight; // in kilograms
    int steps;
    float distance; // in kilometers
    int calories; // burnt calories
} FitnessTracker;

// Function to initialize a new fitness tracker
void initFitnessTracker(FitnessTracker *tracker) {
    strcpy(tracker->name, "Unknown");
    tracker->age = 0;
    tracker->weight = 0.0;
    tracker->steps = 0;
    tracker->distance = 0.0;
    tracker->calories = 0;
}

// Function to display the fitness data
void displayFitnessData(FitnessTracker *tracker) {
    printf("\n--- Fitness Tracker Data ---\n");
    printf("Name: %s\n", tracker->name);
    printf("Age: %d\n", tracker->age);
    printf("Weight: %.2f kg\n", tracker->weight);
    printf("Steps Walked: %d\n", tracker->steps);
    printf("Distance Covered: %.2f km\n", tracker->distance);
    printf("Calories Burnt: %d\n", tracker->calories);
    printf("---------------------------\n");
}

// Function to log steps and calculate distance and calories burnt
void logSteps(FitnessTracker *tracker, int steps) {
    tracker->steps += steps;
    tracker->distance += steps * 0.0008; // Assuming 0.0008 km per step
    tracker->calories += (int)(steps * 0.05); // Assuming 0.05 calories burnt per step
}

// Function to update user information
void updateUserInfo(FitnessTracker *tracker) {
    printf("Enter your name: ");
    fgets(tracker->name, sizeof(tracker->name), stdin);
    tracker->name[strcspn(tracker->name, "\n")] = 0; // Remove newline character
    
    printf("Enter your age: ");
    scanf("%d", &tracker->age);
    
    printf("Enter your weight in kg: ");
    scanf("%f", &tracker->weight);
    
    // Clear the input buffer
    while(getchar() != '\n');
}

// Main function
int main() {
    FitnessTracker myTracker;
    initFitnessTracker(&myTracker);

    int choice, steps;
    
    do {
        printf("\n-------- Fitness Tracker Menu --------\n");
        printf("1. Update User Info\n");
        printf("2. Log Steps\n");
        printf("3. Display Fitness Data\n");
        printf("4. Exit\n");
        printf("Select an option: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                updateUserInfo(&myTracker);
                break;
            case 2:
                printf("Enter the number of steps: ");
                scanf("%d", &steps);
                logSteps(&myTracker, steps);
                break;
            case 3:
                displayFitnessData(&myTracker);
                break;
            case 4:
                printf("Exiting program. Stay fit!\n");
                break;
            default:
                printf("Invalid option! Please try again.\n");
                break;
        }

        // Clear the input buffer
        while(getchar() != '\n');

    } while(choice != 4);

    return 0;
}