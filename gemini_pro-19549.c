//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

// Define the states of the traffic light
#define RED 0
#define YELLOW 1
#define GREEN 2

// Define the time (in seconds) that each state should last
#define RED_TIME 10
#define YELLOW_TIME 3
#define GREEN_TIME 15

// Declare the global variables that will be used to keep track of the state of the traffic light and the time remaining in each state
int state = RED;
int timeRemaining = RED_TIME;

// Define the function that will be used to simulate the traffic light
void trafficLight() {
  // While the traffic light is not in the RED state, decrement the time remaining in the current state
  while (state != RED) {
    timeRemaining--;
  }

  // If the time remaining in the current state is 0, transition to the next state
  if (timeRemaining == 0) {
    switch (state) {
      case RED:
        state = GREEN;
        timeRemaining = GREEN_TIME;
        break;
      case GREEN:
        state = YELLOW;
        timeRemaining = YELLOW_TIME;
        break;
      case YELLOW:
        state = RED;
        timeRemaining = RED_TIME;
        break;
    }
  }

  // Print the current state of the traffic light
  switch (state) {
    case RED:
      printf("RED\n");
      break;
    case GREEN:
      printf("GREEN\n");
      break;
    case YELLOW:
      printf("YELLOW\n");
      break;
  }
}

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Simulate the traffic light for 100 iterations
  for (int i = 0; i < 100; i++) {
    trafficLight();
  }

  return 0;
}