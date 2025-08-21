//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

// Define the traffic light states
#define RED 0
#define GREEN 1
#define YELLOW 2

// Define the duration of each state (in seconds)
#define RED_DURATION 10
#define GREEN_DURATION 12
#define YELLOW_DURATION 2

// Get the current time in seconds
unsigned int get_time() {
  return time(NULL);
}

// Set the traffic light state
void set_state(int state) {
  // Set the color of the traffic light
  switch (state) {
    case RED:
      printf("\033[31mRED\033[0m\n");
      break;
    case GREEN:
      printf("\033[32mGREEN\033[0m\n");
      break;
    case YELLOW:
      printf("\033[33mYELLOW\033[0m\n");
      break;
  }

  // Set the duration of the state
  switch (state) {
    case RED:
      sleep(RED_DURATION);
      break;
    case GREEN:
      sleep(GREEN_DURATION);
      break;
    case YELLOW:
      sleep(YELLOW_DURATION);
      break;
  }
}

// Main function
int main() {
  // Set the initial state of the traffic light
  int state = RED;

  // Loop forever, changing the state of the traffic light at the appropriate time
  while (1) {
    // Get the current time
    unsigned int current_time = get_time();

    // Set the state of the traffic light
    switch (state) {
      case RED:
        if (current_time % (RED_DURATION + GREEN_DURATION + YELLOW_DURATION) == RED_DURATION) {
          state = GREEN;
        }
        break;
      case GREEN:
        if (current_time % (RED_DURATION + GREEN_DURATION + YELLOW_DURATION) == RED_DURATION + GREEN_DURATION) {
          state = YELLOW;
        }
        break;
      case YELLOW:
        if (current_time % (RED_DURATION + GREEN_DURATION + YELLOW_DURATION) == RED_DURATION + GREEN_DURATION + YELLOW_DURATION) {
          state = RED;
        }
        break;
    }

    // Set the color of the traffic light
    set_state(state);
  }

  return 0;
}