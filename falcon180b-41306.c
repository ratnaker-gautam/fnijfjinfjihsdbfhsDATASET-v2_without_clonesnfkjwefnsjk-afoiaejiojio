//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LENGTH 100
#define MAX_WORKOUT_LENGTH 100

typedef struct {
    char name[MAX_ENTRY_LENGTH];
    int duration;
    int calories;
    int distance;
    int steps;
    int heartRate;
    time_t timestamp;
} Entry;

typedef struct {
    Entry entries[MAX_ENTRIES];
    int numEntries;
} FitnessTracker;

void initialize(FitnessTracker* tracker) {
    tracker->numEntries = 0;
}

void addEntry(FitnessTracker* tracker, const char* name, int duration, int calories, int distance, int steps, int heartRate) {
    if (tracker->numEntries >= MAX_ENTRIES) {
        printf("Error: Maximum number of entries reached.\n");
        return;
    }

    Entry entry = {
       .name = name,
       .duration = duration,
       .calories = calories,
       .distance = distance,
       .steps = steps,
       .heartRate = heartRate,
       .timestamp = time(NULL)
    };

    strncpy(tracker->entries[tracker->numEntries++].name, name, MAX_ENTRY_LENGTH);
}

void displayEntries(const FitnessTracker* tracker) {
    printf("Name\tDuration\tCalories\tDistance\tSteps\tHeart Rate\tTimestamp\n");
    for (int i = 0; i < tracker->numEntries; i++) {
        printf("%s\t%d\t%d\t%d\t%d\t%d\t%ld\n",
                tracker->entries[i].name,
                tracker->entries[i].duration,
                tracker->entries[i].calories,
                tracker->entries[i].distance,
                tracker->entries[i].steps,
                tracker->entries[i].heartRate,
                tracker->entries[i].timestamp);
    }
}

void displaySummary(const FitnessTracker* tracker) {
    int totalDuration = 0;
    int totalCalories = 0;
    int totalDistance = 0;
    int totalSteps = 0;
    int totalHeartRate = 0;

    for (int i = 0; i < tracker->numEntries; i++) {
        totalDuration += tracker->entries[i].duration;
        totalCalories += tracker->entries[i].calories;
        totalDistance += tracker->entries[i].distance;
        totalSteps += tracker->entries[i].steps;
        totalHeartRate += tracker->entries[i].heartRate;
    }

    printf("Summary:\n");
    printf("Total Duration: %d\n", totalDuration);
    printf("Total Calories: %d\n", totalCalories);
    printf("Total Distance: %d\n", totalDistance);
    printf("Total Steps: %d\n", totalSteps);
    printf("Average Heart Rate: %d\n", totalHeartRate / tracker->numEntries);
}

void main() {
    FitnessTracker tracker;
    initialize(&tracker);

    addEntry(&tracker, "Running", 30, 200, 3000, 5000, 120);
    addEntry(&tracker, "Cycling", 45, 300, 6000, 8000, 130);
    addEntry(&tracker, "Swimming", 60, 400, 8000, 10000, 140);

    displayEntries(&tracker);
    displaySummary(&tracker);
}