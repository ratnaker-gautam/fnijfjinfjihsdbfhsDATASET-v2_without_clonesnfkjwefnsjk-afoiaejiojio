//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Define the maximum number of exercises that can be tracked
#define MAX_EXERCISES 10

// Define the structure for an exercise
typedef struct {
    char name[50];
    int duration;
    int caloriesBurned;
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

    session->numExercises++;
}

// Function to print the details of a workout session
void printWorkoutSession(WorkoutSession *session) {
    printf("Workout Session:\n");
    printf("-----------------\n");

    for (int i = 0; i < session->numExercises; i++) {
        printf("Exercise %d:\n", i + 1);
        printf("Name: %s\n", session->exercises[i].name);
        printf("Duration: %d minutes\n", session->exercises[i].duration);
        printf("Calories Burned: %d\n", session->exercises[i].caloriesBurned);
        printf("\n");
    }
}

// Function to calculate the total calories burned in a workout session
int getTotalCaloriesBurned(WorkoutSession *session) {
    int totalCaloriesBurned = 0;

    for (int i = 0; i < session->numExercises; i++) {
        totalCaloriesBurned += session->exercises[i].caloriesBurned;
    }

    return totalCaloriesBurned;
}

int main() {
    WorkoutSession workoutSession;
    initWorkoutSession(&workoutSession);

    addExercise(&workoutSession, "Jogging", 30, 300);
    addExercise(&workoutSession, "Push-Ups", 15, 100);
    addExercise(&workoutSession, "Squats", 20, 200);

    printWorkoutSession(&workoutSession);

    int totalCaloriesBurned = getTotalCaloriesBurned(&workoutSession);
    printf("Total Calories Burned: %d\n", totalCaloriesBurned);

    return 0;
}