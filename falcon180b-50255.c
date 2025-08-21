//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: systematic
#include <stdio.h>
#include <stdlib.h>

// Define the maximum number of activities that can be tracked
#define MAX_ACTIVITIES 10

// Define the structure for each activity
typedef struct {
    char name[50];
    int duration;
    int calories;
} Activity;

// Function to add a new activity
void addActivity(Activity activities[], int numActivities, char name[], int duration, int calories) {
    if (numActivities >= MAX_ACTIVITIES) {
        printf("Error: Maximum number of activities reached.\n");
        return;
    }
    strcpy(activities[numActivities].name, name);
    activities[numActivities].duration = duration;
    activities[numActivities].calories = calories;
    numActivities++;
}

// Function to display all activities
void displayActivities(Activity activities[], int numActivities) {
    printf("Activities:\n");
    for (int i = 0; i < numActivities; i++) {
        printf("%s - Duration: %d minutes - Calories burned: %d\n", activities[i].name, activities[i].duration, activities[i].calories);
    }
}

// Function to calculate total calories burned
int calculateTotalCalories(Activity activities[], int numActivities) {
    int totalCalories = 0;
    for (int i = 0; i < numActivities; i++) {
        totalCalories += activities[i].calories;
    }
    return totalCalories;
}

int main() {
    Activity activities[MAX_ACTIVITIES];
    int numActivities = 0;

    // Add some sample activities
    addActivity(activities, numActivities, "Running", 30, 300);
    addActivity(activities, numActivities, "Cycling", 45, 400);
    addActivity(activities, numActivities, "Swimming", 60, 500);

    // Display all activities
    displayActivities(activities, numActivities);

    // Calculate total calories burned
    int totalCalories = calculateTotalCalories(activities, numActivities);
    printf("\nTotal calories burned: %d\n", totalCalories);

    return 0;
}