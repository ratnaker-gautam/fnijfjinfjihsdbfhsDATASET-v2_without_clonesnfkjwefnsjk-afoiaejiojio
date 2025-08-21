//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum number of workouts that can be stored
#define MAX_WORKOUTS 100

// Define the structure for each workout
typedef struct {
    char exercise[50];
    int reps;
    int sets;
    int weight;
    time_t timestamp;
} Workout;

// Define the global array to store all workouts
Workout workouts[MAX_WORKOUTS];

// Define the number of workouts currently stored
int numWorkouts = 0;

// Function to add a new workout
void addWorkout(char* exercise, int reps, int sets, int weight) {
    // Check if there is space for a new workout
    if (numWorkouts >= MAX_WORKOUTS) {
        printf("Cannot add workout, maximum number of workouts reached.\n");
        return;
    }

    // Get the current time
    time_t now = time(NULL);

    // Fill in the workout structure
    strcpy(workouts[numWorkouts].exercise, exercise);
    workouts[numWorkouts].reps = reps;
    workouts[numWorkouts].sets = sets;
    workouts[numWorkouts].weight = weight;
    workouts[numWorkouts].timestamp = now;

    // Increment the number of workouts
    numWorkouts++;
}

// Function to display all workouts
void displayWorkouts() {
    printf("Workout History:\n");
    for (int i = 0; i < numWorkouts; i++) {
        printf("%s - %d reps, %d sets, %d lbs - %s\n", workouts[i].exercise, workouts[i].reps, workouts[i].sets, workouts[i].weight, ctime(&workouts[i].timestamp));
    }
}

// Main function
int main() {
    int choice;

    do {
        // Display the menu
        printf("Fitness Tracker Menu:\n");
        printf("1. Add Workout\n");
        printf("2. Display Workout History\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        // Perform the chosen action
        switch (choice) {
            case 1:
                // Prompt the user for the workout details
                char exercise[50];
                int reps, sets, weight;
                printf("Enter the name of the exercise: ");
                scanf("%s", exercise);
                printf("Enter the number of reps: ");
                scanf("%d", &reps);
                printf("Enter the number of sets: ");
                scanf("%d", &sets);
                printf("Enter the weight (in lbs): ");
                scanf("%d", &weight);

                // Add the workout
                addWorkout(exercise, reps, sets, weight);
                break;
            case 2:
                // Display the workout history
                displayWorkouts();
                break;
            case 3:
                // Exit the program
                printf("Exiting...\n");
                break;
            default:
                // Invalid choice, display an error message
                printf("Invalid choice.\n");
        }

    } while (choice!= 3);

    return 0;
}