//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the states of the traffic light
#define RED 0
#define YELLOW 1
#define GREEN 2

// Define the duration of each state (in seconds)
#define RED_DURATION 30
#define YELLOW_DURATION 5
#define GREEN_DURATION 45

// Function to calculate the next state of the traffic light
int nextState(int currentState, int timeElapsed) {
  // If the current state is red and the time elapsed is greater than or equal to the red duration, then the next state is yellow
  if (currentState == RED && timeElapsed >= RED_DURATION) {
    return YELLOW;
  }
  // If the current state is yellow and the time elapsed is greater than or equal to the yellow duration, then the next state is green
  else if (currentState == YELLOW && timeElapsed >= YELLOW_DURATION) {
    return GREEN;
  }
  // If the current state is green and the time elapsed is greater than or equal to the green duration, then the next state is red
  else if (currentState == GREEN && timeElapsed >= GREEN_DURATION) {
    return RED;
  }
  // Otherwise, the next state is the same as the current state
  else {
    return currentState;
  }
}

// Main function
int main() {
  // Initialize the traffic light state to red and the time elapsed to 0
  int state = RED;
  int timeElapsed = 0;

  // Run the traffic light controller until the user exits the program
  while (1) {
    // Print the current state of the traffic light
    printf("Current state: ");
    switch (state) {
      case RED:
        printf("RED\n");
        break;
      case YELLOW:
        printf("YELLOW\n");
        break;
      case GREEN:
        printf("GREEN\n");
        break;
    }

    // Increment the time elapsed by 1 second
    timeElapsed++;

    // Calculate the next state of the traffic light
    state = nextState(state, timeElapsed);
  }

  return 0;
}