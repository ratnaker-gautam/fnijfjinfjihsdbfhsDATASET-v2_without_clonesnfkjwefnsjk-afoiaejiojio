//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_FITNESS_ACTIVITIES 20
#define MAX_ACTIVITY_NAME_LENGTH 50
#define MAX_ACTIVITY_DURATION_MINUTES 180

typedef struct {
    char name[MAX_ACTIVITY_NAME_LENGTH];
    int duration;
} FitnessActivity;

typedef struct {
    int numActivities;
    FitnessActivity activities[MAX_FITNESS_ACTIVITIES];
} FitnessTracker;

void initializeTracker(FitnessTracker* tracker) {
    tracker->numActivities = 0;
}

void addActivity(FitnessTracker* tracker, const char* activityName, int durationMinutes) {
    if (tracker->numActivities >= MAX_FITNESS_ACTIVITIES) {
        printf("Error: Cannot add more than %d activities.\n", MAX_FITNESS_ACTIVITIES);
        return;
    }

    strncpy(tracker->activities[tracker->numActivities].name, activityName, MAX_ACTIVITY_NAME_LENGTH);
    tracker->activities[tracker->numActivities].duration = durationMinutes;

    tracker->numActivities++;
}

void displayActivities(const FitnessTracker* tracker) {
    printf("Fitness Activities:\n");
    for (int i = 0; i < tracker->numActivities; i++) {
        printf("%s - %d minutes\n", tracker->activities[i].name, tracker->activities[i].duration);
    }
}

void calculateTotalDuration(const FitnessTracker* tracker, int* totalDurationMinutes) {
    *totalDurationMinutes = 0;
    for (int i = 0; i < tracker->numActivities; i++) {
        *totalDurationMinutes += tracker->activities[i].duration;
    }
}

int main() {
    FitnessTracker tracker;
    initializeTracker(&tracker);

    addActivity(&tracker, "Running", 30);
    addActivity(&tracker, "Cycling", 45);
    addActivity(&tracker, "Swimming", 60);

    displayActivities(&tracker);

    int totalDurationMinutes;
    calculateTotalDuration(&tracker, &totalDurationMinutes);
    printf("Total duration of fitness activities: %d minutes\n", totalDurationMinutes);

    return 0;
}