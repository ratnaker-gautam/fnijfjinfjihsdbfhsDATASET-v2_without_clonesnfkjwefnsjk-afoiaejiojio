//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_WORKOUTS 1000

// Struct to hold a workout
typedef struct {
    char name[50];
    int duration;
    time_t start_time;
    time_t end_time;
    int calories_burned;
} workout;

// Function to add a workout
void add_workout(workout *workouts, int num_workouts, char *name, int duration, int calories_burned) {
    if (num_workouts >= MAX_WORKOUTS) {
        printf("Error: Maximum number of workouts reached.\n");
        return;
    }
    strcpy(workouts[num_workouts].name, name);
    workouts[num_workouts].duration = duration;
    workouts[num_workouts].calories_burned = calories_burned;
    workouts[num_workouts].start_time = time(NULL);
    workouts[num_workouts].end_time = workouts[num_workouts].start_time;
}

// Function to display workouts
void display_workouts(workout *workouts, int num_workouts) {
    printf("Workout Name\tDuration\tCalories Burned\n");
    for (int i = 0; i < num_workouts; i++) {
        printf("%s\t\t%d\t\t%d\n", workouts[i].name, workouts[i].duration, workouts[i].calories_burned);
    }
}

// Function to calculate calories burned based on duration and intensity
int calculate_calories(int duration, int intensity) {
    return (duration * intensity) / 60;
}

int main() {
    int num_workouts = 0;
    workout workouts[MAX_WORKOUTS];

    // Add a workout
    add_workout(workouts, num_workouts, "Jogging", 30, 3);

    // Display workouts
    display_workouts(workouts, num_workouts);

    // Calculate calories burned for a workout
    int calories_burned = calculate_calories(30, 3);
    printf("Calories burned: %d\n", calories_burned);

    return 0;
}