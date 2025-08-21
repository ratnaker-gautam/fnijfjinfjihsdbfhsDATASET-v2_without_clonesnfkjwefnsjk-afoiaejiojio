//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>
#include <math.h>

#define PI 3.14159
#define MAX_HEART_RATE 200
#define MIN_HEART_RATE 50
#define MAX_STEPS 10000
#define MIN_STEPS 0
#define MAX_CALORIES 5000
#define MIN_CALORIES 0
#define MAX_DISTANCE 10000
#define MIN_DISTANCE 0

// Function to calculate heart rate
int getHeartRate(int beatsPerMinute) {
    return beatsPerMinute;
}

// Function to calculate steps
int getSteps() {
    return rand() % MAX_STEPS + MIN_STEPS;
}

// Function to calculate calories burned
int getCalories(int heartRate, int steps) {
    return heartRate * steps / 100;
}

// Function to calculate distance traveled
int getDistance(int steps) {
    return steps / 10;
}

// Function to display fitness data
void displayFitnessData(int heartRate, int steps, int calories, int distance) {
    printf("Heart Rate: %d beats per minute\n", heartRate);
    printf("Steps: %d\n", steps);
    printf("Calories Burned: %d\n", calories);
    printf("Distance Traveled: %d meters\n", distance);
}

int main() {
    srand(time(NULL));
    int heartRate = getHeartRate(rand() % MAX_HEART_RATE + MIN_HEART_RATE);
    int steps = getSteps();
    int calories = getCalories(heartRate, steps);
    int distance = getDistance(steps);
    displayFitnessData(heartRate, steps, calories, distance);
    return 0;
}