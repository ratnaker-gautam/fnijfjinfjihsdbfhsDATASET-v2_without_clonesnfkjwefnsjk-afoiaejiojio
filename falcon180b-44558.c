//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_WORKOUTS 10
#define MAX_STEPS 10000
#define MAX_DISTANCE 1000
#define MAX_CALORIES 1000
#define MAX_HEARTRATE 200

typedef struct {
    char name[50];
    int steps;
    float distance;
    int calories;
    int heartrate;
    time_t timestamp;
} Workout;

void addWorkout(Workout* workouts, int numWorkouts, char* name, int steps, float distance, int calories, int heartrate) {
    if (numWorkouts >= MAX_WORKOUTS) {
        printf("Error: Maximum number of workouts reached.\n");
        return;
    }

    strcpy(workouts[numWorkouts].name, name);
    workouts[numWorkouts].steps = steps;
    workouts[numWorkouts].distance = distance;
    workouts[numWorkouts].calories = calories;
    workouts[numWorkouts].heartrate = heartrate;
    workouts[numWorkouts].timestamp = time(NULL);

    numWorkouts++;
}

void displayWorkout(Workout workout) {
    printf("Name: %s\n", workout.name);
    printf("Steps: %d\n", workout.steps);
    printf("Distance: %.2f km\n", workout.distance);
    printf("Calories burned: %d\n", workout.calories);
    printf("Average heart rate: %d bpm\n", workout.heartrate);
    printf("Timestamp: %s\n", ctime(&workout.timestamp));
}

void displayWorkouts(Workout* workouts, int numWorkouts) {
    printf("Workouts:\n");
    for (int i = 0; i < numWorkouts; i++) {
        displayWorkout(workouts[i]);
    }
}

int main() {
    Workout workouts[MAX_WORKOUTS];
    int numWorkouts = 0;

    addWorkout(workouts, numWorkouts, "Morning Run", 5000, 5.0, 300, 150);
    addWorkout(workouts, numWorkouts, "Evening Walk", 10000, 10.0, 500, 120);

    displayWorkouts(workouts, numWorkouts);

    return 0;
}