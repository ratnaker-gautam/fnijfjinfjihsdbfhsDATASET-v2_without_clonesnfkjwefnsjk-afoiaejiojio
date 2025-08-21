//Gemma-7B DATASET v1.0 Category: Fitness Tracker ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 10

typedef struct FitnessTracker {
  int stepsTaken;
  int distanceTraveled;
  float caloriesBurned;
  char date;
} FitnessTracker;

void calculateCalories(FitnessTracker *tracker) {
  int activityLevel = tracker->stepsTaken;
  float totalCalories = 0;

  if (activityLevel <= 1000) {
    totalCalories = (activityLevel * 0.01) * 200;
  } else if (activityLevel > 1000 && activityLevel <= 2000) {
    totalCalories = (activityLevel * 0.01) * 250;
  } else if (activityLevel > 2000) {
    totalCalories = (activityLevel * 0.01) * 300;
  }

  tracker->caloriesBurned = totalCalories;
}

int main() {
  FitnessTracker tracker[MAX_SIZE];
  int i = 0;

  // Initialize the tracker
  for (i = 0; i < MAX_SIZE; i++) {
    tracker[i].stepsTaken = 0;
    tracker[i].distanceTraveled = 0;
    tracker[i].caloriesBurned = 0.0f;
    tracker[i].date = '\0';
  }

  // Calculate calories for each tracker
  calculateCalories(&tracker[0]);
  calculateCalories(&tracker[1]);

  // Print the results
  printf("Fitness Tracker Data:\n");
  printf("--------------------\n");
  printf("Steps Taken: %d\n", tracker[0].stepsTaken);
  printf("Distance Traveled: %d miles\n", tracker[0].distanceTraveled);
  printf("Calories Burned: %.2f\n", tracker[0].caloriesBurned);
  printf("Date: %c\n", tracker[0].date);

  printf("--------------------\n");
  printf("Steps Taken: %d\n", tracker[1].stepsTaken);
  printf("Distance Traveled: %d miles\n", tracker[1].distanceTraveled);
  printf("Calories Burned: %.2f\n", tracker[1].caloriesBurned);
  printf("Date: %c\n", tracker[1].date);

  return 0;
}