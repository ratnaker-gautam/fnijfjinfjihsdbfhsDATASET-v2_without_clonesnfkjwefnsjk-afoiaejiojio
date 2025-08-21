//Gemma-7B DATASET v1.0 Category: Fitness Tracker ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define a struct to store fitness data
typedef struct FitnessData {
    int stepsTaken;
    int distanceTraveled;
    float heartRate;
    time_t timestamp;
} FitnessData;

// Function to calculate the average heart rate
int calculateAverageHeartRate(FitnessData data) {
    int totalHeartRate = data.heartRate * data.stepsTaken;
    return totalHeartRate / data.stepsTaken;
}

// Function to store fitness data
void storeFitnessData(FitnessData data) {
    FILE *file = fopen("fitness_data.txt", "a");
    fprintf(file, "%d, %d, %.2f, %ld\n", data.stepsTaken, data.distanceTraveled, data.heartRate, data.timestamp);
    fclose(file);
}

// Main function
int main() {
    // Create a fitness data structure
    FitnessData data;

    // Get the current time
    time_t timestamp = time(NULL);

    // Get the number of steps taken
    int stepsTaken = 1000;

    // Get the distance traveled
    int distanceTraveled = 5000;

    // Get the heart rate
    float heartRate = 70.5;

    // Store the fitness data
    data.stepsTaken = stepsTaken;
    data.distanceTraveled = distanceTraveled;
    data.heartRate = heartRate;
    data.timestamp = timestamp;
    storeFitnessData(data);

    // Calculate the average heart rate
    int averageHeartRate = calculateAverageHeartRate(data);

    // Print the average heart rate
    printf("Your average heart rate is: %d\n", averageHeartRate);

    return 0;
}