//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: real-life
#include <stdio.h>
#include <stdlib.h>

// Define the struct for the fitness data
typedef struct {
    int steps;
    int caloriesBurned;
    int distanceTraveled;
    int heartRate;
    int hoursSlept;
} FitnessData;

// Function to initialize the fitness data
void initializeFitnessData(FitnessData* data) {
    data->steps = 0;
    data->caloriesBurned = 0;
    data->distanceTraveled = 0;
    data->heartRate = 0;
    data->hoursSlept = 0;
}

// Function to print the fitness data
void printFitnessData(FitnessData* data) {
    printf("Steps: %d\n", data->steps);
    printf("Calories Burned: %d\n", data->caloriesBurned);
    printf("Distance Traveled: %d\n", data->distanceTraveled);
    printf("Heart Rate: %d\n", data->heartRate);
    printf("Hours Slept: %d\n", data->hoursSlept);
}

// Function to update the steps
void updateSteps(FitnessData* data, int newSteps) {
    data->steps += newSteps;
}

// Function to update the calories burned
void updateCaloriesBurned(FitnessData* data, int newCaloriesBurned) {
    data->caloriesBurned += newCaloriesBurned;
}

// Function to update the distance traveled
void updateDistanceTraveled(FitnessData* data, int newDistanceTraveled) {
    data->distanceTraveled += newDistanceTraveled;
}

// Function to update the heart rate
void updateHeartRate(FitnessData* data, int newHeartRate) {
    data->heartRate = newHeartRate;
}

// Function to update the hours slept
void updateHoursSlept(FitnessData* data, int newHoursSlept) {
    data->hoursSlept += newHoursSlept;
}

int main() {
    // Initialize the fitness data
    FitnessData fitnessData;
    initializeFitnessData(&fitnessData);

    // Update the steps
    updateSteps(&fitnessData, 10000);

    // Update the calories burned
    updateCaloriesBurned(&fitnessData, 500);

    // Update the distance traveled
    updateDistanceTraveled(&fitnessData, 5);

    // Update the heart rate
    updateHeartRate(&fitnessData, 75);

    // Update the hours slept
    updateHoursSlept(&fitnessData, 8);

    // Print the fitness data
    printFitnessData(&fitnessData);

    return 0;
}