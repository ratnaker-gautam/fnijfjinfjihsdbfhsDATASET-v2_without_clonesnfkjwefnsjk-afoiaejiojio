//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum number of exercises that can be tracked
#define MAX_EXERCISES 10

// Define the structure for an exercise
typedef struct {
    char name[50];
    int duration;
    int caloriesBurned;
    time_t startTime;
} Exercise;

// Define the structure for a workout session
typedef struct {
    int numExercises;
    Exercise exercises[MAX_EXERCISES];
} WorkoutSession;

// Function to initialize a workout session
void initWorkoutSession(WorkoutSession *session) {
    session->numExercises = 0;
}

// Function to add an exercise to a workout session
void addExercise(WorkoutSession *session, char *name, int duration, int caloriesBurned) {
    if (session->numExercises >= MAX_EXERCISES) {
        printf("Error: Maximum number of exercises reached.\n");
        return;
    }

    strcpy(session->exercises[session->numExercises].name, name);
    session->exercises[session->numExercises].duration = duration;
    session->exercises[session->numExercises].caloriesBurned = caloriesBurned;
    session->exercises[session->numExercises].startTime = time(NULL);

    session->numExercises++;
}

// Function to display the summary of a workout session
void displayWorkoutSummary(WorkoutSession *session) {
    printf("Workout Summary:\n");
    printf("Number of exercises: %d\n", session->numExercises);

    for (int i = 0; i < session->numExercises; i++) {
        printf("Exercise %d:\n", i+1);
        printf("Name: %s\n", session->exercises[i].name);
        printf("Duration: %d seconds\n", session->exercises[i].duration);
        printf("Calories burned: %d\n\n", session->exercises[i].caloriesBurned);
    }
}

// Main function
int main() {
    // Initialize a workout session
    WorkoutSession session;
    initWorkoutSession(&session);

    // Add exercises to the workout session
    addExercise(&session, "Running", 30, 200);
    addExercise(&session, "Cycling", 45, 300);

    // Display the summary of the workout session
    displayWorkoutSummary(&session);

    return 0;
}