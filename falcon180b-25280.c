//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum number of exercises that can be tracked
#define MAX_EXERCISES 10

// Define the structure for an exercise
typedef struct {
    char name[50];
    int duration;
    time_t start_time;
} Exercise;

// Define the structure for a workout
typedef struct {
    Exercise exercises[MAX_EXERCISES];
    int num_exercises;
} Workout;

// Function to initialize a workout
void init_workout(Workout *workout) {
    workout->num_exercises = 0;
}

// Function to add an exercise to a workout
void add_exercise(Workout *workout, char *name, int duration) {
    if (workout->num_exercises >= MAX_EXERCISES) {
        printf("Cannot add more exercises, maximum limit reached.\n");
        return;
    }

    strcpy(workout->exercises[workout->num_exercises].name, name);
    workout->exercises[workout->num_exercises].duration = duration;
    workout->exercises[workout->num_exercises].start_time = time(NULL);
    workout->num_exercises++;
}

// Function to print the details of a workout
void print_workout(Workout *workout) {
    printf("Workout Details:\n");
    printf("-----------------\n");

    printf("Number of exercises: %d\n", workout->num_exercises);

    for (int i = 0; i < workout->num_exercises; i++) {
        printf("Exercise %d:\n", i+1);
        printf("Name: %s\n", workout->exercises[i].name);
        printf("Duration: %d seconds\n", workout->exercises[i].duration);
        printf("Start time: %s\n", ctime(&workout->exercises[i].start_time));
        printf("\n");
    }
}

// Function to calculate the total duration of a workout
int calc_total_duration(Workout *workout) {
    int total_duration = 0;

    for (int i = 0; i < workout->num_exercises; i++) {
        total_duration += workout->exercises[i].duration;
    }

    return total_duration;
}

int main() {
    Workout workout;
    init_workout(&workout);

    // Add exercises to the workout
    add_exercise(&workout, "Running", 300);
    add_exercise(&workout, "Push-ups", 100);
    add_exercise(&workout, "Sit-ups", 200);

    // Print the details of the workout
    print_workout(&workout);

    // Calculate the total duration of the workout
    int total_duration = calc_total_duration(&workout);
    printf("Total duration of the workout: %d seconds\n", total_duration);

    return 0;
}