//Gemma-7B DATASET v1.0 Category: Fitness Tracker ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define a structure to store fitness data
typedef struct FitnessData {
    int heartRate;
    int stepsTaken;
    double distanceTraveled;
    double caloriesBurnt;
} FitnessData;

// Function to calculate heart rate
int calculateHeartRate(int age) {
    return 220 - (6.83 * age);
}

// Function to calculate steps taken
int calculateStepsTaken(double distance) {
    return (int)(distance * 1000);
}

// Function to calculate distance traveled
double calculateDistanceTraveled(double time) {
    return time * 5;
}

// Function to calculate calories burned
double calculateCaloriesBurnt(int heartRate, int stepsTaken) {
    return (heartRate * stepsTaken) / 200;
}

int main() {
    // Create a structure instance
    FitnessData fitnessData;

    // Get the current time
    time_t currentTime = time(NULL);

    // Calculate heart rate
    fitnessData.heartRate = calculateHeartRate(25);

    // Calculate steps taken
    fitnessData.stepsTaken = calculateStepsTaken(2.5);

    // Calculate distance traveled
    fitnessData.distanceTraveled = calculateDistanceTraveled(0.5);

    // Calculate calories burned
    fitnessData.caloriesBurnt = calculateCaloriesBurnt(fitnessData.heartRate, fitnessData.stepsTaken);

    // Print the fitness data
    printf("Heart Rate: %d\n", fitnessData.heartRate);
    printf("Steps Taken: %d\n", fitnessData.stepsTaken);
    printf("Distance Traveled: %.2lf miles\n", fitnessData.distanceTraveled);
    printf("Calories Burnt: %.2lf calories\n", fitnessData.caloriesBurnt);

    return 0;
}