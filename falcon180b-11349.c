//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum number of exercises and reps
#define MAX_EXERCISES 10
#define MAX_REPS 100

// Define the structure for an exercise
typedef struct {
    char name[50];
    int reps;
} Exercise;

// Define the structure for a workout
typedef struct {
    int num_exercises;
    Exercise exercises[MAX_EXERCISES];
} Workout;

// Function to print the current date and time
void print_date_and_time() {
    time_t now = time(NULL);
    struct tm *t = localtime(&now);

    printf("Current date and time: %s", asctime(t));
}

// Function to initialize a workout with default values
void init_workout(Workout *workout) {
    workout->num_exercises = 0;
}

// Function to add an exercise to a workout
void add_exercise(Workout *workout, char *name, int reps) {
    if (workout->num_exercises >= MAX_EXERCISES) {
        printf("Error: Cannot add more than %d exercises.\n", MAX_EXERCISES);
        return;
    }

    strcpy(workout->exercises[workout->num_exercises].name, name);
    workout->exercises[workout->num_exercises].reps = reps;

    workout->num_exercises++;
}

// Function to print a workout summary
void print_workout_summary(Workout *workout) {
    printf("Workout Summary:\n");
    printf("=================\n");

    if (workout->num_exercises == 0) {
        printf("No exercises added.\n");
        return;
    }

    int total_reps = 0;

    for (int i = 0; i < workout->num_exercises; i++) {
        printf("Exercise %d: %s (%d reps)\n", i + 1, workout->exercises[i].name, workout->exercises[i].reps);
        total_reps += workout->exercises[i].reps;
    }

    printf("Total reps: %d\n", total_reps);
}

// Main function
int main() {
    Workout my_workout;
    init_workout(&my_workout);

    add_exercise(&my_workout, "Push-ups", 20);
    add_exercise(&my_workout, "Squats", 30);
    add_exercise(&my_workout, "Crunches", 50);

    print_date_and_time();
    print_workout_summary(&my_workout);

    return 0;
}