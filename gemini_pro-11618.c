//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: accurate
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdint.h>
#include <time.h>

// Function to set the traffic light state
void set_traffic_light_state(bool state) {
  // TODO: Implement this function to set the traffic light state (green/red)
}

int main() {
  // Traffic light states
  enum TrafficLightState {
    GREEN,
    YELLOW,
    RED
  };

  // Current traffic light state
  enum TrafficLightState current_state = GREEN;

  // Time (in seconds) to stay in each state
  int green_time = 10;
  int yellow_time = 3;
  int red_time = 15;

  // Initialize the random number generator
  srand(time(NULL));

  // Main loop
  while (true) {
    // Display the current traffic light state
    printf("Current state: %s\n", current_state == GREEN ? "GREEN" : (current_state == YELLOW ? "YELLOW" : "RED"));

    // Wait for the specified amount of time in the current state
    int wait_time;
    switch (current_state) {
      case GREEN:
        wait_time = green_time;
        break;
      case YELLOW:
        wait_time = yellow_time;
        break;
      case RED:
        wait_time = red_time;
        break;
    }
    sleep(wait_time);

    // Change the traffic light state
    switch (current_state) {
      case GREEN:
        current_state = YELLOW;
        break;
      case YELLOW:
        current_state = RED;
        break;
      case RED:
        // Randomly choose between green and yellow
        if (rand() % 2 == 0) {
          current_state = GREEN;
        } else {
          current_state = YELLOW;
        }
        break;
    }

    // Set the traffic light state
    set_traffic_light_state(current_state == GREEN);
  }

  return 0;
}