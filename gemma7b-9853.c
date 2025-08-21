//Gemma-7B DATASET v1.0 Category: Fitness Tracker ; Style: rigorous
#include <stdio.h>
#include <string.h>
#include <time.h>

#define MAX_BUFFER_SIZE 1024

typedef struct FitnessTracker {
    char name[MAX_BUFFER_SIZE];
    int age;
    double height;
    double weight;
    double targetHeartRate;
    double currentHeartRate;
    double stepsTaken;
    double distanceTraveled;
    time_t timestamp;
} FitnessTracker;

void calculateTargetHeartRate(FitnessTracker *fitTracker) {
    fitTracker->targetHeartRate = 220 - (fitTracker->age * 2);
}

void calculateCurrentHeartRate(FitnessTracker *fitTracker) {
    fitTracker->currentHeartRate = (fitTracker->stepsTaken * 0.02) + 60;
}

void trackFitness(FitnessTracker *fitTracker) {
    time_t now = time(NULL);
    fitTracker->timestamp = now;
    printf("Name: %s\n", fitTracker->name);
    printf("Age: %d\n", fitTracker->age);
    printf("Height: %.2f\n", fitTracker->height);
    printf("Weight: %.2f\n", fitTracker->weight);
    printf("Target Heart Rate: %.2f\n", fitTracker->targetHeartRate);
    printf("Current Heart Rate: %.2f\n", fitTracker->currentHeartRate);
    printf("Steps Taken: %d\n", fitTracker->stepsTaken);
    printf("Distance Traveled: %.2f miles\n", fitTracker->distanceTraveled);
    printf("Timestamp: %s\n", ctime(fitTracker->timestamp));
    printf("\n");
}

int main() {
    FitnessTracker fitTracker;
    strcpy(fitTracker.name, "John Doe");
    fitTracker.age = 25;
    fitTracker.height = 5.10;
    fitTracker.weight = 80.00;
    fitTracker.targetHeartRate = 0.00;
    fitTracker.currentHeartRate = 0.00;
    fitTracker.stepsTaken = 10000;
    fitTracker.distanceTraveled = 2.50;

    calculateTargetHeartRate(&fitTracker);
    calculateCurrentHeartRate(&fitTracker);
    trackFitness(&fitTracker);

    return 0;
}