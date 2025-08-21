//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_STEPS 100000 // Maximum number of steps per day
#define MAX_DISTANCE 100000 // Maximum distance per day
#define MAX_CALORIES 10000 // Maximum calories burned per day
#define MAX_HEARTRATE 200 // Maximum heart rate
#define MAX_SLEEP 24 // Maximum hours of sleep per day

typedef struct {
    int steps; // Number of steps taken
    float distance; // Distance traveled in meters
    int calories; // Calories burned
    int heartRate; // Heart rate in beats per minute
    int sleep; // Hours of sleep
} FitnessData;

FitnessData fitnessData = {0}; // Initialize fitness data

void updateFitnessData() {
    fitnessData.steps++;
    fitnessData.distance += 3.3; // Assuming an average stride length of 3.3 feet
    fitnessData.calories += 0.1; // Assuming 0.1 calories burned per step
    fitnessData.heartRate += rand() % 20; // Randomly increase heart rate by 1-20 beats per minute
    fitnessData.sleep += rand() % 8; // Randomly increase sleep by 0-7 hours
}

void printFitnessData() {
    printf("Steps: %d\n", fitnessData.steps);
    printf("Distance: %.2f meters\n", fitnessData.distance);
    printf("Calories burned: %d\n", fitnessData.calories);
    printf("Heart rate: %d beats per minute\n", fitnessData.heartRate);
    printf("Sleep: %d hours\n", fitnessData.sleep);
}

int main() {
    srand(time(NULL)); // Seed the random number generator with the current time

    int steps = 0;
    float distance = 0;
    int calories = 0;
    int heartRate = rand() % MAX_HEARTRATE; // Randomly generate an initial heart rate
    int sleep = rand() % MAX_SLEEP; // Randomly generate an initial amount of sleep

    while (steps < MAX_STEPS || distance < MAX_DISTANCE || calories < MAX_CALORIES || heartRate < MAX_HEARTRATE || sleep < MAX_SLEEP) {
        updateFitnessData();
        printFitnessData();
        steps = fitnessData.steps;
        distance = fitnessData.distance;
        calories = fitnessData.calories;
        heartRate = fitnessData.heartRate;
        sleep = fitnessData.sleep;
    }

    return 0;
}