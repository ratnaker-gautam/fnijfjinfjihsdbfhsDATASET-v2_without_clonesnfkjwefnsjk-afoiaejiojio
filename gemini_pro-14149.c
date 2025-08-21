//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

// Define the states of the traffic light
#define RED 0
#define YELLOW 1
#define GREEN 2

// Define the duration of each state (in seconds)
#define RED_DURATION 15
#define YELLOW_DURATION 5
#define GREEN_DURATION 20

// Create a function to set the state of the traffic light
void set_state(int state) {
  switch (state) {
    case RED:
      printf("Red light on\n");
      break;
    case YELLOW:
      printf("Yellow light on\n");
      break;
    case GREEN:
      printf("Green light on\n");
      break;
    default:
      printf("Invalid state\n");
  }
}

// Create a function to run the traffic light cycle
void run_cycle() {
  // Set the initial state of the traffic light to red
  int state = RED;

  // Run the traffic light cycle until the user presses 'q'
  while (1) {
    // Set the state of the traffic light
    set_state(state);

    // Sleep for the duration of the current state
    sleep(state == RED ? RED_DURATION : (state == YELLOW ? YELLOW_DURATION : GREEN_DURATION));

    // Advance to the next state
    state = (state + 1) % 3;

    // Check if the user has pressed 'q'
    if (getchar() == 'q') {
      break;
    }
  }
}

// Main function
int main() {
  // Run the traffic light cycle
  run_cycle();

  return 0;
}