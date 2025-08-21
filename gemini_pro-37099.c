//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Define the number of traffic lights
#define NUM_TRAFFIC_LIGHTS 3

// Define the states of a traffic light
#define RED 0
#define YELLOW 1
#define GREEN 2

// Define the time (in seconds) that each state should last
#define RED_TIME 30
#define YELLOW_TIME 5
#define GREEN_TIME 45

// Define the state of each traffic light
int traffic_light_states[NUM_TRAFFIC_LIGHTS];

// Define the time (in seconds) that each traffic light has been in its current state
int traffic_light_times[NUM_TRAFFIC_LIGHTS];

// Define the main function
int main(void) {
  // Initialize the traffic light states and times
  for (int i = 0; i < NUM_TRAFFIC_LIGHTS; i++) {
    traffic_light_states[i] = RED;
    traffic_light_times[i] = 0;
  }

  // Run the traffic light controller
  while (true) {
    // Check if any of the traffic lights have been in their current state for too long
    for (int i = 0; i < NUM_TRAFFIC_LIGHTS; i++) {
      if (traffic_light_times[i] >= RED_TIME) {
        traffic_light_states[i] = YELLOW;
      } else if (traffic_light_times[i] >= YELLOW_TIME) {
        traffic_light_states[i] = GREEN;
      }
    }

    // Increment the time that each traffic light has been in its current state
    for (int i = 0; i < NUM_TRAFFIC_LIGHTS; i++) {
      traffic_light_times[i]++;
    }

    // Print the current state of each traffic light
    for (int i = 0; i < NUM_TRAFFIC_LIGHTS; i++) {
      switch (traffic_light_states[i]) {
        case RED:
          printf("Traffic light %d is red.\n", i);
          break;
        case YELLOW:
          printf("Traffic light %d is yellow.\n", i);
          break;
        case GREEN:
          printf("Traffic light %d is green.\n", i);
          break;
      }
    }

    // Sleep for one second
    sleep(1);
  }

  return 0;
}