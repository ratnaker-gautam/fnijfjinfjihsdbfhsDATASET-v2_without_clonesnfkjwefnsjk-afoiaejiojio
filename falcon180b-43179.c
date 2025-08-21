//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of workouts that can be tracked
#define MAX_WORKOUTS 100

// Define the maximum length of a workout name
#define MAX_WORKOUT_NAME_LENGTH 50

// Define the structure for a workout
typedef struct {
    char name[MAX_WORKOUT_NAME_LENGTH];
    int duration;
    int calories_burned;
} Workout;

// Define the structure for a fitness tracker
typedef struct {
    Workout workouts[MAX_WORKOUTS];
    int num_workouts;
} FitnessTracker;

// Function to initialize a fitness tracker
void init_fitness_tracker(FitnessTracker* tracker) {
    tracker->num_workouts = 0;
}

// Function to add a workout to the fitness tracker
void add_workout(FitnessTracker* tracker, const char* name, int duration, int calories_burned) {
    if (tracker->num_workouts >= MAX_WORKOUTS) {
        printf("Error: Cannot add more workouts. Maximum limit reached.\n");
        return;
    }

    strncpy(tracker->workouts[tracker->num_workouts].name, name, MAX_WORKOUT_NAME_LENGTH);
    tracker->workouts[tracker->num_workouts].duration = duration;
    tracker->workouts[tracker->num_workouts].calories_burned = calories_burned;

    tracker->num_workouts++;
}

// Function to display the summary of all workouts in the fitness tracker
void display_summary(const FitnessTracker* tracker) {
    printf("Total number of workouts: %d\n", tracker->num_workouts);

    int total_duration = 0;
    int total_calories_burned = 0;

    for (int i = 0; i < tracker->num_workouts; i++) {
        total_duration += tracker->workouts[i].duration;
        total_calories_burned += tracker->workouts[i].calories_burned;
    }

    printf("Total duration: %d minutes\n", total_duration);
    printf("Total calories burned: %d\n", total_calories_burned);
}

// Main function
int main() {
    FitnessTracker tracker;
    init_fitness_tracker(&tracker);

    add_workout(&tracker, "Running", 30, 300);
    add_workout(&tracker, "Swimming", 45, 400);
    add_workout(&tracker, "Cycling", 60, 500);

    display_summary(&tracker);

    return 0;
}