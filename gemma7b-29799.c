//Gemma-7B DATASET v1.0 Category: Fitness Tracker ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the C Fitness Tracker structure
typedef struct CFitnessTracker {
  char name[20];
  int stepsTaken;
  int caloriesBurned;
  int heartRate;
} CFitnessTracker;

// Function to add steps to a fitness tracker
void addSteps(CFitnessTracker *tracker, int steps) {
  tracker->stepsTaken += steps;
}

// Function to add calories burned to a fitness tracker
void addCalories(CFitnessTracker *tracker, int calories) {
  tracker->caloriesBurned += calories;
}

// Function to add heart rate to a fitness tracker
void addHeartRate(CFitnessTracker *tracker, int heartRate) {
  tracker->heartRate = heartRate;
}

int main() {
  // Create a fitness tracker
  CFitnessTracker tracker;
  strcpy(tracker.name, "John Doe");
  tracker.stepsTaken = 0;
  tracker.caloriesBurned = 0;
  tracker.heartRate = 0;

  // Add steps to the fitness tracker
  addSteps(&tracker, 1000);

  // Add calories burned to the fitness tracker
  addCalories(&tracker, 2000);

  // Add heart rate to the fitness tracker
  addHeartRate(&tracker, 80);

  // Print the fitness tracker information
  printf("Name: %s\n", tracker.name);
  printf("Steps Taken: %d\n", tracker.stepsTaken);
  printf("Calories Burned: %d\n", tracker.caloriesBurned);
  printf("Heart Rate: %d\n", tracker.heartRate);

  return 0;
}