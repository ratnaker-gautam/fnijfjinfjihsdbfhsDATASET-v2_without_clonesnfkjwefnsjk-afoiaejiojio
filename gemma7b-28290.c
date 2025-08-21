//Gemma-7B DATASET v1.0 Category: Fitness Tracker ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>

// Define the structure of a fitness tracker data
typedef struct FitnessTrackerData {
    int stepsTaken;
    int distanceTraveled;
    int caloriesBurned;
    int heartRate;
} FitnessTrackerData;

// Function to calculate the number of steps taken
int calculateStepsTaken(int timeSpentWalking) {
    return timeSpentWalking * 100;
}

// Function to calculate the distance traveled
int calculateDistanceTraveled(int stepsTaken) {
    return stepsTaken * 2;
}

// Function to calculate the number of calories burned
int calculateCaloriesBurned(int stepsTaken) {
    return stepsTaken * 20;
}

// Function to calculate the heart rate
int calculateHeartRate(int age) {
    return 220 - (age * 2);
}

// Main function
int main() {
    // Create a fitness tracker data structure
    FitnessTrackerData fitnessTrackerData;

    // Get the user's age, time spent walking, and number of steps taken
    int age = 25;
    int timeSpentWalking = 30;
    int stepsTaken = calculateStepsTaken(timeSpentWalking);

    // Calculate the distance traveled, calories burned, and heart rate
    fitnessTrackerData.distanceTraveled = calculateDistanceTraveled(stepsTaken);
    fitnessTrackerData.caloriesBurned = calculateCaloriesBurned(stepsTaken);
    fitnessTrackerData.heartRate = calculateHeartRate(age);

    // Print the fitness tracker data
    printf("**Fitness Tracker Data:**\n");
    printf("Steps taken: %d\n", fitnessTrackerData.stepsTaken);
    printf("Distance traveled: %d miles\n", fitnessTrackerData.distanceTraveled);
    printf("Calories burned: %d calories\n", fitnessTrackerData.caloriesBurned);
    printf("Heart rate: %d beats per minute\n", fitnessTrackerData.heartRate);

    return 0;
}