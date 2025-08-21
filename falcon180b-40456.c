//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: authentic
#include <stdio.h>
#include <stdlib.h>

// Define structure for a workout session
typedef struct {
    char *name;
    int duration;
    int caloriesBurned;
} workoutSession;

// Function to print a workout session
void printWorkoutSession(workoutSession session) {
    printf("Name: %s\nDuration: %d minutes\nCalories burned: %d\n", session.name, session.duration, session.caloriesBurned);
}

// Function to calculate calories burned based on duration and intensity
int calculateCaloriesBurned(int duration, int intensity) {
    return (duration * intensity) / 10;
}

// Function to add a workout session to the fitness tracker
void addWorkoutSession(workoutSession *sessions, int numSessions, char *name, int duration, int intensity) {
    // Check if there is space for a new session
    if (numSessions == 0) {
        printf("No workout sessions found.\n");
        return;
    }

    // Allocate memory for a new session
    sessions = realloc(sessions, sizeof(workoutSession) * (numSessions + 1));

    // Initialize the new session
    sessions[numSessions].name = name;
    sessions[numSessions].duration = duration;
    sessions[numSessions].caloriesBurned = calculateCaloriesBurned(duration, intensity);

    // Increment the number of sessions
    numSessions++;
}

// Function to display the fitness tracker
void displayFitnessTracker(workoutSession *sessions, int numSessions) {
    printf("Fitness Tracker\n");
    printf("================\n");

    if (numSessions == 0) {
        printf("No workout sessions found.\n");
        return;
    }

    printf("Workout Sessions:\n");
    for (int i = 0; i < numSessions; i++) {
        printWorkoutSession(sessions[i]);
    }
}

// Main function
int main() {
    // Initialize the fitness tracker
    workoutSession *sessions = NULL;
    int numSessions = 0;

    // Add some workout sessions
    addWorkoutSession(sessions, numSessions, "Running", 30, 5);
    addWorkoutSession(sessions, numSessions, "Swimming", 45, 3);

    // Display the fitness tracker
    displayFitnessTracker(sessions, numSessions);

    // Free memory allocated for the sessions
    for (int i = 0; i < numSessions; i++) {
        free(sessions[i].name);
    }
    free(sessions);

    return 0;
}