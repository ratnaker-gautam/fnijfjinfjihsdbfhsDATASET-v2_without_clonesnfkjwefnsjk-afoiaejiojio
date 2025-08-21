//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: modular
#include <stdio.h>
#include <stdlib.h>

// Define the states of the traffic light
enum traffic_light_state {
  RED,
  YELLOW,
  GREEN
};

// Define the duration of each state in seconds
#define RED_DURATION 10
#define YELLOW_DURATION 5
#define GREEN_DURATION 15

// Define the actions to take in each state
void red_light(void) {
  printf("Red light is on.\n");
}

void yellow_light(void) {
  printf("Yellow light is on.\n");
}

void green_light(void) {
  printf("Green light is on.\n");
}

// Define the state transition function
enum traffic_light_state next_state(enum traffic_light_state current_state) {
  switch (current_state) {
    case RED:
      return YELLOW;
    case YELLOW:
      return GREEN;
    case GREEN:
      return RED;
    default:
      return RED;
  }
}

// Main function
int main(void) {
  // Initialize the traffic light state to RED
  enum traffic_light_state state = RED;

  // Run the traffic light controller forever
  while (1) {
    // Execute the actions for the current state
    switch (state) {
      case RED:
        red_light();
        break;
      case YELLOW:
        yellow_light();
        break;
      case GREEN:
        green_light();
        break;
    }

    // Sleep for the duration of the current state
    sleep(state == RED ? RED_DURATION : (state == YELLOW ? YELLOW_DURATION : GREEN_DURATION));

    // Transition to the next state
    state = next_state(state);
  }

  return 0;
}