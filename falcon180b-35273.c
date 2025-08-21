//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_STEPS 10000 // Maximum number of steps to track per day
#define MAX_DISTANCE 10000 // Maximum distance to track per day
#define MAX_CALORIES 10000 // Maximum calories to track per day
#define MAX_HEARTRATE 200 // Maximum heart rate to track per day

typedef struct {
    int steps;
    int distance;
    int calories;
    int heartRate;
    time_t timestamp;
} FitnessData;

void initFitnessTracker() {
    printf("Initializing Fitness Tracker...\n");
}

void trackSteps(int steps) {
    printf("Tracking %d steps...\n", steps);
}

void trackDistance(int distance) {
    printf("Tracking %d distance...\n", distance);
}

void trackCalories(int calories) {
    printf("Tracking %d calories...\n", calories);
}

void trackHeartRate(int heartRate) {
    printf("Tracking %d heart rate...\n", heartRate);
}

void displayFitnessData(FitnessData* data) {
    printf("Fitness Data:\n");
    printf("Steps: %d\n", data->steps);
    printf("Distance: %d\n", data->distance);
    printf("Calories: %d\n", data->calories);
    printf("Heart Rate: %d\n", data->heartRate);
    printf("Timestamp: %s\n", ctime(&data->timestamp));
}

int main() {
    initFitnessTracker();

    FitnessData data;
    data.steps = 0;
    data.distance = 0;
    data.calories = 0;
    data.heartRate = 0;
    data.timestamp = time(NULL);

    trackSteps(1000);
    trackDistance(5000);
    trackCalories(2000);
    trackHeartRate(120);

    displayFitnessData(&data);

    return 0;
}