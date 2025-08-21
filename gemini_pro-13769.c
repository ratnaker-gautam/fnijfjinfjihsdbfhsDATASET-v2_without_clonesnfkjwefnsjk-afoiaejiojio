//GEMINI-pro DATASET v1.0 Category: Fitness Tracker ; Style: genius
// A fitness tracker that's both functional and stylish!

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <time.h>

// Define the maximum number of steps that can be recorded
#define MAX_STEPS 1000000

// Define the maximum number of calories that can be burned
#define MAX_CALORIES 100000

// Define the maximum number of minutes that can be spent exercising
#define MAX_MINUTES 1440

// Define the maximum number of heart rate measurements that can be stored
#define MAX_HEART_RATE_MEASUREMENTS 1000

// Create a struct to store the fitness tracker data
typedef struct FitnessTrackerData {
    uint32_t steps;
    uint32_t calories;
    uint32_t minutes;
    uint32_t heartRateMeasurements[MAX_HEART_RATE_MEASUREMENTS];
    uint32_t heartRateAverage;
} FitnessTrackerData;

// Create a function to initialize the fitness tracker data
void initFitnessTrackerData(FitnessTrackerData *data) {
    data->steps = 0;
    data->calories = 0;
    data->minutes = 0;
    data->heartRateAverage = 0;
    for (int i = 0; i < MAX_HEART_RATE_MEASUREMENTS; i++) {
        data->heartRateMeasurements[i] = 0;
    }
}

// Create a function to add steps to the fitness tracker data
void addSteps(FitnessTrackerData *data, uint32_t steps) {
    if (data->steps + steps <= MAX_STEPS) {
        data->steps += steps;
    }
}

// Create a function to add calories to the fitness tracker data
void addCalories(FitnessTrackerData *data, uint32_t calories) {
    if (data->calories + calories <= MAX_CALORIES) {
        data->calories += calories;
    }
}

// Create a function to add minutes to the fitness tracker data
void addMinutes(FitnessTrackerData *data, uint32_t minutes) {
    if (data->minutes + minutes <= MAX_MINUTES) {
        data->minutes += minutes;
    }
}

// Create a function to add a heart rate measurement to the fitness tracker data
void addHeartRateMeasurement(FitnessTrackerData *data, uint32_t heartRate) {
    if (data->heartRateAverage + heartRate <= MAX_HEART_RATE_MEASUREMENTS * 255) {
        data->heartRateMeasurements[data->heartRateAverage++] = heartRate;
    }
}

// Create a function to calculate the average heart rate
uint32_t calculateAverageHeartRate(FitnessTrackerData *data) {
    return data->heartRateAverage / MAX_HEART_RATE_MEASUREMENTS;
}

// Create a function to print the fitness tracker data
void printFitnessTrackerData(FitnessTrackerData *data) {
    printf("Steps: %u\n", data->steps);
    printf("Calories: %u\n", data->calories);
    printf("Minutes: %u\n", data->minutes);
    printf("Average Heart Rate: %u\n", calculateAverageHeartRate(data));
}

// Create a function to main
int main() {
    // Initialize the fitness tracker data
    FitnessTrackerData data;
    initFitnessTrackerData(&data);

    // Add some steps, calories, and minutes to the fitness tracker data
    addSteps(&data, 10000);
    addCalories(&data, 500);
    addMinutes(&data, 60);

    // Add some heart rate measurements to the fitness tracker data
    addHeartRateMeasurement(&data, 70);
    addHeartRateMeasurement(&data, 80);
    addHeartRateMeasurement(&data, 90);

    // Print the fitness tracker data
    printFitnessTrackerData(&data);

    return 0;
}