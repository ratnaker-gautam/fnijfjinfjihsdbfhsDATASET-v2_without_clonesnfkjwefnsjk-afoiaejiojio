//Code Llama-13B DATASET v1.0 Category: Fitness Tracker ; Style: detailed
#include <stdio.h>
#include <stdlib.h>

// Struct to store fitness tracker data
struct FitnessTracker {
    int age;
    float weight;
    float height;
    float bmi;
    int activity_level;
};

// Function to calculate BMI
float calculate_bmi(float weight, float height) {
    return weight / (height * height);
}

// Function to calculate daily calorie needs
int calculate_daily_calories(int age, float weight, float height, int activity_level) {
    // Use the Mifflin-St Jeor equation to calculate daily calorie needs
    return (10 * weight) + (6.25 * height) - (5 * age) + (activity_level * 100);
}

// Function to display fitness tracker data
void display_fitness_tracker(struct FitnessTracker *tracker) {
    printf("Fitness Tracker Data\n");
    printf("-------------------\n");
    printf("Age: %d\n", tracker->age);
    printf("Weight: %f\n", tracker->weight);
    printf("Height: %f\n", tracker->height);
    printf("BMI: %f\n", tracker->bmi);
    printf("Daily Calories: %d\n", calculate_daily_calories(tracker->age, tracker->weight, tracker->height, tracker->activity_level));
}

// Function to update fitness tracker data
void update_fitness_tracker(struct FitnessTracker *tracker, int age, float weight, float height, int activity_level) {
    tracker->age = age;
    tracker->weight = weight;
    tracker->height = height;
    tracker->bmi = calculate_bmi(weight, height);
    tracker->activity_level = activity_level;
}

int main() {
    // Initialize fitness tracker data
    struct FitnessTracker tracker;
    tracker.age = 25;
    tracker.weight = 70.0;
    tracker.height = 170.0;
    tracker.bmi = calculate_bmi(tracker.weight, tracker.height);
    tracker.activity_level = 3;

    // Display fitness tracker data
    display_fitness_tracker(&tracker);

    // Update fitness tracker data
    update_fitness_tracker(&tracker, 26, 72.0, 172.0, 4);

    // Display updated fitness tracker data
    display_fitness_tracker(&tracker);

    return 0;
}