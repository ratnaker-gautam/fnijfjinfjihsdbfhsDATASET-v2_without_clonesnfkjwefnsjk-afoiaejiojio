//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of exercises that can be tracked
#define MAX_EXERCISES 10

// Define the structure for an exercise
typedef struct {
    char name[50];
    int duration;
    int calories_burned;
} Exercise;

// Define the structure for a workout
typedef struct {
    int num_exercises;
    Exercise exercises[MAX_EXERCISES];
} Workout;

// Function to add an exercise to a workout
void add_exercise(Workout* workout, char* name, int duration, int calories_burned) {
    if (workout->num_exercises >= MAX_EXERCISES) {
        printf("Error: Maximum number of exercises reached.\n");
        return;
    }

    strcpy(workout->exercises[workout->num_exercises].name, name);
    workout->exercises[workout->num_exercises].duration = duration;
    workout->exercises[workout->num_exercises].calories_burned = calories_burned;

    workout->num_exercises++;
}

// Function to display the details of a workout
void display_workout(Workout* workout) {
    printf("Workout Details:\n");
    printf("Number of exercises: %d\n", workout->num_exercises);

    for (int i = 0; i < workout->num_exercises; i++) {
        printf("\nExercise %d:\n", i+1);
        printf("Name: %s\n", workout->exercises[i].name);
        printf("Duration: %d minutes\n", workout->exercises[i].duration);
        printf("Calories burned: %d\n\n", workout->exercises[i].calories_burned);
    }
}

// Function to calculate the total calories burned in a workout
int calculate_total_calories(Workout* workout) {
    int total_calories = 0;

    for (int i = 0; i < workout->num_exercises; i++) {
        total_calories += workout->exercises[i].calories_burned;
    }

    return total_calories;
}

int main() {
    // Initialize the workout
    Workout workout;
    workout.num_exercises = 0;

    // Add exercises to the workout
    add_exercise(&workout, "Running", 30, 300);
    add_exercise(&workout, "Cycling", 45, 400);
    add_exercise(&workout, "Swimming", 60, 500);

    // Display the details of the workout
    display_workout(&workout);

    // Calculate the total calories burned in the workout
    int total_calories = calculate_total_calories(&workout);
    printf("\nTotal calories burned: %d\n", total_calories);

    return 0;
}