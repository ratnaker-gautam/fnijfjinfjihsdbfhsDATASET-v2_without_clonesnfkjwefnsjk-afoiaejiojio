//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of activities that can be tracked
#define MAX_ACTIVITIES 10

// Define the structure for an activity
typedef struct {
    char name[50];
    int duration;
    int calories;
} Activity;

// Define the structure for a fitness tracker
typedef struct {
    char name[50];
    int age;
    int weight;
    int height;
    Activity activities[MAX_ACTIVITIES];
    int numActivities;
} FitnessTracker;

// Function to initialize a fitness tracker
void initFitnessTracker(FitnessTracker *ft) {
    strcpy(ft->name, "Unknown");
    ft->age = 0;
    ft->weight = 0;
    ft->height = 0;
    ft->numActivities = 0;
}

// Function to add an activity to the fitness tracker
void addActivity(FitnessTracker *ft, char *name, int duration, int calories) {
    if (ft->numActivities >= MAX_ACTIVITIES) {
        printf("Error: Maximum number of activities reached.\n");
        return;
    }

    strcpy(ft->activities[ft->numActivities].name, name);
    ft->activities[ft->numActivities].duration = duration;
    ft->activities[ft->numActivities].calories = calories;

    ft->numActivities++;
}

// Function to display the activities for a fitness tracker
void displayActivities(FitnessTracker *ft) {
    printf("Activities:\n");

    for (int i = 0; i < ft->numActivities; i++) {
        printf("%s: %d minutes, %d calories\n", ft->activities[i].name, ft->activities[i].duration, ft->activities[i].calories);
    }
}

// Function to calculate the total calories burned for a fitness tracker
int calculateTotalCalories(FitnessTracker *ft) {
    int totalCalories = 0;

    for (int i = 0; i < ft->numActivities; i++) {
        totalCalories += ft->activities[i].calories;
    }

    return totalCalories;
}

int main() {
    // Initialize a fitness tracker
    FitnessTracker ft;
    initFitnessTracker(&ft);

    // Add activities to the fitness tracker
    addActivity(&ft, "Running", 30, 300);
    addActivity(&ft, "Cycling", 45, 400);

    // Display the activities for the fitness tracker
    displayActivities(&ft);

    // Calculate the total calories burned for the fitness tracker
    int totalCalories = calculateTotalCalories(&ft);

    // Display the total calories burned for the fitness tracker
    printf("Total calories burned: %d\n", totalCalories);

    return 0;
}