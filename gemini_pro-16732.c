//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the states of the traffic light
#define RED 0
#define YELLOW 1
#define GREEN 2

// Define the duration of each state in seconds
#define RED_DURATION 10
#define YELLOW_DURATION 5
#define GREEN_DURATION 15

// Define the probability of a car arriving at each intersection
#define CAR_ARRIVAL_PROBABILITY 0.5

// Generate a random number between 0 and 1
double rand01() {
  return (double)rand() / (double)RAND_MAX;
}

// Simulate the arrival of a car at an intersection
int carArrives() {
  return rand01() < CAR_ARRIVAL_PROBABILITY;
}

// Simulate the change of state of the traffic light
int changeState(int state) {
  switch (state) {
    case RED:
      return YELLOW;
    case YELLOW:
      return GREEN;
    case GREEN:
      return RED;
  }
}

// Simulate the traffic light controller
void trafficLightController() {
  // Initialize the state of the traffic light
  int state = RED;

  // Initialize the time remaining in the current state
  int timeRemaining = RED_DURATION;

  // Loop until the user exits the program
  while (1) {
    // Decrement the time remaining in the current state
    timeRemaining--;

    // Check if a car has arrived at the intersection
    int carArrived = carArrives();

    // If a car has arrived and the traffic light is red, change the state to yellow
    if (carArrived && state == RED) {
      state = YELLOW;
      timeRemaining = YELLOW_DURATION;
    }

    // If the time remaining in the current state is zero, change the state
    if (timeRemaining == 0) {
      state = changeState(state);

      // If the new state is red, reset the time remaining to the red duration
      if (state == RED) {
        timeRemaining = RED_DURATION;
      }
      // If the new state is yellow, reset the time remaining to the yellow duration
      else if (state == YELLOW) {
        timeRemaining = YELLOW_DURATION;
      }
      // If the new state is green, reset the time remaining to the green duration
      else if (state == GREEN) {
        timeRemaining = GREEN_DURATION;
      }
    }

    // Print the current state of the traffic light
    printf("State: %d\n", state);
    printf("Time remaining: %d\n", timeRemaining);
  }
}

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Simulate the traffic light controller
  trafficLightController();

  return 0;
}