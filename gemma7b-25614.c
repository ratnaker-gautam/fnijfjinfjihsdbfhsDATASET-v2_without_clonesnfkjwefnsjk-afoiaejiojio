//Gemma-7B DATASET v1.0 Category: Fitness Tracker ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a modular function to calculate heart rate
int calculateHeartRate(int age, int gender) {
    int heartRate = 0;

    if (gender == 0) { // Female
        heartRate = 220 - (6.99 * age) - (0.63 * age);
    } else if (gender == 1) { // Male
        heartRate = 220 - (6.99 * age) - (0.63 * age);
    }

    return heartRate;
}

// Define a modular function to track steps
int trackSteps(int steps) {
    int totalSteps = 0;

    totalSteps += steps;

    return totalSteps;
}

// Define a modular function to calculate distance
int calculateDistance(int steps, int stepsPerMile) {
    int distance = 0;

    distance = steps * stepsPerMile;

    return distance;
}

// Main function
int main() {
    // Get the user's age, gender, and number of steps taken
    int age = 25;
    int gender = 1;
    int steps = 10000;

    // Calculate the user's heart rate
    int heartRate = calculateHeartRate(age, gender);

    // Track the user's steps
    int totalSteps = trackSteps(steps);

    // Calculate the user's distance traveled
    int distance = calculateDistance(totalSteps, 3000);

    // Display the results
    printf("Your heart rate is: %d", heartRate);
    printf("\nYour total number of steps is: %d", totalSteps);
    printf("\nYour distance traveled is: %d miles", distance);

    return 0;
}