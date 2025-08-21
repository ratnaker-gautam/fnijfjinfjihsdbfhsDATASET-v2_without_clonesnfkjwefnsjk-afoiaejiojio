//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_WORKOUTS 100
#define MAX_STEPS 10000
#define MAX_CALORIES 10000
#define MAX_DISTANCE 1000

typedef struct {
    int steps;
    double calories;
    double distance;
} Workout;

Workout workouts[MAX_WORKOUTS];
int num_workouts = 0;

void add_workout(double steps, double calories, double distance) {
    if (num_workouts >= MAX_WORKOUTS) {
        printf("Error: Maximum number of workouts reached.\n");
        return;
    }

    workouts[num_workouts].steps = steps;
    workouts[num_workouts].calories = calories;
    workouts[num_workouts].distance = distance;

    num_workouts++;
}

void display_workouts(int start_index, int end_index) {
    printf("Workouts %d to %d:\n", start_index, end_index);
    for (int i = start_index; i <= end_index; i++) {
        printf("%d: Steps: %d, Calories: %f, Distance: %f\n", i, workouts[i].steps, workouts[i].calories, workouts[i].distance);
    }
}

void calculate_average_steps(int start_index, int end_index) {
    double total_steps = 0;
    for (int i = start_index; i <= end_index; i++) {
        total_steps += workouts[i].steps;
    }

    double average_steps = total_steps / (end_index - start_index + 1);
    printf("Average steps: %f\n", average_steps);
}

void calculate_average_calories(int start_index, int end_index) {
    double total_calories = 0;
    for (int i = start_index; i <= end_index; i++) {
        total_calories += workouts[i].calories;
    }

    double average_calories = total_calories / (end_index - start_index + 1);
    printf("Average calories: %f\n", average_calories);
}

void calculate_average_distance(int start_index, int end_index) {
    double total_distance = 0;
    for (int i = start_index; i <= end_index; i++) {
        total_distance += workouts[i].distance;
    }

    double average_distance = total_distance / (end_index - start_index + 1);
    printf("Average distance: %f\n", average_distance);
}

int main() {
    srand(time(NULL));

    add_workout(rand() % MAX_STEPS, rand() % MAX_CALORIES, rand() % MAX_DISTANCE);
    add_workout(rand() % MAX_STEPS, rand() % MAX_CALORIES, rand() % MAX_DISTANCE);
    add_workout(rand() % MAX_STEPS, rand() % MAX_CALORIES, rand() % MAX_DISTANCE);

    printf("All workouts:\n");
    display_workouts(0, num_workouts - 1);

    printf("\nWorkouts 0 to 2:\n");
    calculate_average_steps(0, 2);
    calculate_average_calories(0, 2);
    calculate_average_distance(0, 2);

    return 0;
}