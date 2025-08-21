//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum number of exercises
#define MAX_EXERCISES 10

// Define the structure for an exercise
typedef struct {
    char name[50];
    int duration;
    int calories;
} Exercise;

// Define the structure for a workout session
typedef struct {
    int numExercises;
    Exercise exercises[MAX_EXERCISES];
} WorkoutSession;

// Function to calculate the total calories burned during a workout session
int calculateTotalCalories(WorkoutSession* session) {
    int totalCalories = 0;
    for (int i = 0; i < session->numExercises; i++) {
        totalCalories += session->exercises[i].calories;
    }
    return totalCalories;
}

// Function to display the details of a workout session
void displayWorkoutDetails(WorkoutSession* session) {
    printf("Workout Session Details:\n");
    printf("Total Exercises: %d\n", session->numExercises);
    printf("Total Calories Burned: %d\n", calculateTotalCalories(session));
}

// Function to add an exercise to a workout session
void addExercise(WorkoutSession* session, char* name, int duration, int calories) {
    if (session->numExercises >= MAX_EXERCISES) {
        printf("Cannot add more exercises. Maximum limit reached.\n");
        return;
    }

    strcpy(session->exercises[session->numExercises].name, name);
    session->exercises[session->numExercises].duration = duration;
    session->exercises[session->numExercises].calories = calories;
    session->numExercises++;
}

// Function to start a timer for an exercise
void startTimer(int duration) {
    time_t startTime = time(NULL);
    time_t endTime = startTime + duration;

    while (difftime(time(NULL), startTime) < duration) {
        printf("Time remaining: %d seconds\n", duration - difftime(time(NULL), startTime));
        fflush(stdout);
        sleep(1);
    }

    printf("Exercise completed!\n");
}

int main() {
    WorkoutSession session;
    session.numExercises = 0;

    // Add exercises to the workout session
    addExercise(&session, "Running", 30, 300);
    addExercise(&session, "Cycling", 45, 450);
    addExercise(&session, "Swimming", 60, 600);

    // Display the details of the workout session
    displayWorkoutDetails(&session);

    // Start the timer for each exercise
    startTimer(session.exercises[0].duration);
    startTimer(session.exercises[1].duration);
    startTimer(session.exercises[2].duration);

    return 0;
}