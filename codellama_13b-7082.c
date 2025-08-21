//Code Llama-13B DATASET v1.0 Category: Fitness Tracker ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to represent a fitness tracker
typedef struct {
    int age;
    double weight;
    double height;
    double bmi;
    double calories_burned;
    double distance_traveled;
    double steps_taken;
} FitnessTracker;

// Function to calculate BMI
double calculate_bmi(FitnessTracker *tracker) {
    tracker->bmi = tracker->weight / (tracker->height * tracker->height);
    return tracker->bmi;
}

// Function to calculate calories burned
double calculate_calories_burned(FitnessTracker *tracker) {
    tracker->calories_burned = tracker->weight * tracker->height * tracker->steps_taken;
    return tracker->calories_burned;
}

// Function to calculate distance traveled
double calculate_distance_traveled(FitnessTracker *tracker) {
    tracker->distance_traveled = tracker->steps_taken * 0.5;
    return tracker->distance_traveled;
}

// Function to display fitness tracker data
void display_fitness_tracker(FitnessTracker *tracker) {
    printf("Age: %d\n", tracker->age);
    printf("Weight: %f\n", tracker->weight);
    printf("Height: %f\n", tracker->height);
    printf("BMI: %f\n", tracker->bmi);
    printf("Calories Burned: %f\n", tracker->calories_burned);
    printf("Distance Traveled: %f\n", tracker->distance_traveled);
    printf("Steps Taken: %f\n", tracker->steps_taken);
}

int main() {
    FitnessTracker tracker;

    // Initialize tracker data
    tracker.age = 25;
    tracker.weight = 65.5;
    tracker.height = 1.7;
    tracker.steps_taken = 10000;

    // Calculate BMI, calories burned, and distance traveled
    calculate_bmi(&tracker);
    calculate_calories_burned(&tracker);
    calculate_distance_traveled(&tracker);

    // Display tracker data
    display_fitness_tracker(&tracker);

    return 0;
}