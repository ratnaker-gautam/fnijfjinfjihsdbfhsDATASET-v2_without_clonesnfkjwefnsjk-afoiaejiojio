//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define the maximum number of exercises
#define MAX_EXERCISES 10

// Define the structure for an exercise
typedef struct {
    char name[50];
    int duration;
    int calories;
} Exercise;

// Define the structure for a workout
typedef struct {
    int numExercises;
    Exercise exercises[MAX_EXERCISES];
} Workout;

// Function to add an exercise to a workout
void addExercise(Workout *workout, int index, char *name, int duration, int calories) {
    strcpy(workout->exercises[index].name, name);
    workout->exercises[index].duration = duration;
    workout->exercises[index].calories = calories;
}

// Function to print a workout
void printWorkout(Workout *workout) {
    printf("Workout:\n");
    printf("---------\n");
    for(int i=0; i<workout->numExercises; i++) {
        printf("%s - %d minutes - %d calories\n", workout->exercises[i].name, workout->exercises[i].duration, workout->exercises[i].calories);
    }
}

// Function to track a workout
void trackWorkout(Workout *workout) {
    time_t startTime, endTime;
    time(&startTime);
    for(int i=0; i<workout->numExercises; i++) {
        printf("Starting %s...\n", workout->exercises[i].name);
        sleep(workout->exercises[i].duration);
        printf("Finished %s.\n", workout->exercises[i].name);
    }
    time(&endTime);
    double duration = difftime(endTime, startTime);
    printf("Workout completed in %.2f minutes.\n", duration/60.0);
}

// Main function
int main() {
    // Define a workout
    Workout workout = {0};
    addExercise(&workout, 0, "Jogging", 30, 300);
    addExercise(&workout, 1, "Push-ups", 10, 50);
    addExercise(&workout, 2, "Sit-ups", 15, 75);
    
    // Print the workout
    printf("Today's workout:\n");
    printWorkout(&workout);
    
    // Track the workout
    trackWorkout(&workout);
    
    return 0;
}