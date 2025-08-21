//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORKOUTS 100

// Struct to hold workout data
typedef struct {
    char name[50];
    int duration;
    int calories;
    time_t timestamp;
} workout_t;

// Function to print a workout
void print_workout(workout_t w) {
    printf("Name: %s\n", w.name);
    printf("Duration (sec): %d\n", w.duration);
    printf("Calories burned: %d\n", w.calories);
    printf("Timestamp: %s\n\n", ctime(&w.timestamp));
}

// Function to add a workout to the list
void add_workout(workout_t workouts[], int n, char name[50], int duration, int calories) {
    if (n >= MAX_WORKOUTS) {
        printf("Error: workout list is full.\n");
        return;
    }

    strcpy(workouts[n].name, name);
    workouts[n].duration = duration;
    workouts[n].calories = calories;
    workouts[n].timestamp = time(NULL);

    printf("Workout added:\n");
    print_workout(workouts[n]);
}

// Function to display the list of workouts
void display_workouts(workout_t workouts[], int n) {
    printf("List of workouts:\n");
    for (int i = 0; i < n; i++) {
        print_workout(workouts[i]);
    }
}

int main() {
    workout_t workouts[MAX_WORKOUTS];
    int n = 0;

    // Initialize the list with some sample data
    add_workout(workouts, n, "Running", 30, 200);
    add_workout(workouts, n, "Swimming", 60, 400);

    // Display the list
    display_workouts(workouts, n);

    return 0;
}