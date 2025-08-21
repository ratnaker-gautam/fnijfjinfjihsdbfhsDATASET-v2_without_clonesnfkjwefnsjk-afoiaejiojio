//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of exercises that can be tracked
#define MAX_EXERCISES 10

// Define the structure for an exercise
typedef struct {
    char name[50];
    int duration;
    int caloriesBurned;
} Exercise;

// Declare an array of exercises
Exercise exercises[MAX_EXERCISES];

// Declare a variable to keep track of the number of exercises
int numExercises;

// Function to add an exercise to the array
void addExercise(char* name, int duration, int caloriesBurned) {
    strcpy(exercises[numExercises].name, name);
    exercises[numExercises].duration = duration;
    exercises[numExercises].caloriesBurned = caloriesBurned;
    numExercises++;
}

// Function to print the details of all exercises
void printExercises() {
    printf("Name\tDuration (minutes)\tCalories Burned\n");
    for (int i = 0; i < numExercises; i++) {
        printf("%s\t%d\t%d\n", exercises[i].name, exercises[i].duration, exercises[i].caloriesBurned);
    }
}

// Function to calculate the total calories burned
int getTotalCaloriesBurned() {
    int totalCaloriesBurned = 0;
    for (int i = 0; i < numExercises; i++) {
        totalCaloriesBurned += exercises[i].caloriesBurned;
    }
    return totalCaloriesBurned;
}

// Main function
int main() {
    // Initialize the number of exercises to 0
    numExercises = 0;

    // Add some sample exercises
    addExercise("Running", 30, 300);
    addExercise("Cycling", 45, 400);
    addExercise("Swimming", 60, 500);

    // Print the details of all exercises
    printExercises();

    // Calculate the total calories burned
    int totalCaloriesBurned = getTotalCaloriesBurned();

    // Print the total calories burned
    printf("\nTotal Calories Burned: %d\n", totalCaloriesBurned);

    return 0;
}