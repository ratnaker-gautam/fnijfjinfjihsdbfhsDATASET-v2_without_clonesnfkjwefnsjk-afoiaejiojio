//Gemma-7B DATASET v1.0 Category: Fitness Tracker ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 256

typedef struct FitnessTracker {
  char name[MAX_BUFFER_SIZE];
  int stepsTaken;
  int caloriesBurned;
  double distanceTraveled;
  double heartRate;
} FitnessTracker;

void initializeFitnessTracker(FitnessTracker* tracker) {
  tracker->name[0] = '\0';
  tracker->stepsTaken = 0;
  tracker->caloriesBurned = 0;
  tracker->distanceTraveled = 0.0;
  tracker->heartRate = 0.0;
}

void trackSteps(FitnessTracker* tracker, int steps) {
  tracker->stepsTaken += steps;
}

void trackCalories(FitnessTracker* tracker, int calories) {
  tracker->caloriesBurned += calories;
}

void trackDistance(FitnessTracker* tracker, double distance) {
  tracker->distanceTraveled += distance;
}

void trackHeartRate(FitnessTracker* tracker, double heartRate) {
  tracker->heartRate = heartRate;
}

void printFitnessTracker(FitnessTracker* tracker) {
  printf("Name: %s\n", tracker->name);
  printf("Steps Taken: %d\n", tracker->stepsTaken);
  printf("Calories Burned: %d\n", tracker->caloriesBurned);
  printf("Distance Traveled: %.2f miles\n", tracker->distanceTraveled);
  printf("Heart Rate: %.2f bpm\n", tracker->heartRate);
}

int main() {
  FitnessTracker tracker;
  initializeFitnessTracker(&tracker);

  trackSteps(&tracker, 1000);
  trackCalories(&tracker, 2000);
  trackDistance(&tracker, 5.0);
  trackHeartRate(&tracker, 70.0);

  printFitnessTracker(&tracker);

  return 0;
}