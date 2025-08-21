//GEMINI-pro DATASET v1.0 Category: Fitness Tracker ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define the maximum number of steps and activities that can be stored
#define MAX_STEPS 1000
#define MAX_ACTIVITIES 100

// Define the structure of a step
typedef struct {
    int timestamp;
    int count;
} Step;

// Define the structure of an activity
typedef struct {
    char *name;
    int duration;
    int caloriesBurned;
} Activity;

// Create an array of steps
Step steps[MAX_STEPS];

// Create an array of activities
Activity activities[MAX_ACTIVITIES];

// Initialize the number of steps and activities to 0
int numSteps = 0;
int numActivities = 0;

// Get the current time in seconds since the epoch
int getTimestamp() {
    time_t t = time(NULL);
    return (int)t;
}

// Add a new step to the array of steps
void addStep(int count) {
    if (numSteps >= MAX_STEPS) {
        printf("Error: Maximum number of steps reached.\n");
        return;
    }

    Step step = {getTimestamp(), count};
    steps[numSteps] = step;
    numSteps++;
}

// Add a new activity to the array of activities
void addActivity(char *name, int duration, int caloriesBurned) {
    if (numActivities >= MAX_ACTIVITIES) {
        printf("Error: Maximum number of activities reached.\n");
        return;
    }

    Activity activity = {name, duration, caloriesBurned};
    activities[numActivities] = activity;
    numActivities++;
}

// Print the steps in the array of steps
void printSteps() {
    printf("Steps:\n");
    for (int i = 0; i < numSteps; i++) {
        Step step = steps[i];
        printf("%d %d\n", step.timestamp, step.count);
    }
}

// Print the activities in the array of activities
void printActivities() {
    printf("Activities:\n");
    for (int i = 0; i < numActivities; i++) {
        Activity activity = activities[i];
        printf("%s %d %d\n", activity.name, activity.duration, activity.caloriesBurned);
    }
}

// Main function
int main() {
    // Add some steps to the array of steps
    addStep(100);
    addStep(200);
    addStep(300);

    // Add some activities to the array of activities
    addActivity("Walking", 30, 200);
    addActivity("Running", 20, 300);

    // Print the steps
    printSteps();

    // Print the activities
    printActivities();

    return 0;
}