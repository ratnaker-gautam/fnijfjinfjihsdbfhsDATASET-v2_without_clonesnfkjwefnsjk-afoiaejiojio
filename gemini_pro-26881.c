//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: safe
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the number of traffic lights
#define NUM_TRAFFIC_LIGHTS 3

// Define the states of a traffic light
typedef enum {
  RED,
  YELLOW,
  GREEN
} traffic_light_state_t;

// Define the current state of each traffic light
traffic_light_state_t traffic_light_states[NUM_TRAFFIC_LIGHTS];

// Define the time (in seconds) that each traffic light will stay in each state
const uint8_t traffic_light_durations[NUM_TRAFFIC_LIGHTS] = {
  10,
  5,
  15
};

// Initialize the traffic light states
void init_traffic_lights() {
  for (uint8_t i = 0; i < NUM_TRAFFIC_LIGHTS; i++) {
    traffic_light_states[i] = RED;
  }
}

// Update the state of each traffic light
void update_traffic_lights() {
  for (uint8_t i = 0; i < NUM_TRAFFIC_LIGHTS; i++) {
    switch (traffic_light_states[i]) {
      case RED:
        if (rand() % 100 < 50) {
          traffic_light_states[i] = YELLOW;
        }
        break;
      case YELLOW:
        traffic_light_states[i] = GREEN;
        break;
      case GREEN:
        traffic_light_states[i] = RED;
        break;
    }
  }
}

// Print the current state of each traffic light
void print_traffic_lights() {
  for (uint8_t i = 0; i < NUM_TRAFFIC_LIGHTS; i++) {
    switch (traffic_light_states[i]) {
      case RED:
        printf("Traffic light %d: RED\n", i);
        break;
      case YELLOW:
        printf("Traffic light %d: YELLOW\n", i);
        break;
      case GREEN:
        printf("Traffic light %d: GREEN\n", i);
        break;
    }
  }
}

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the traffic lights
  init_traffic_lights();

  // Update the traffic lights
  while (true) {
    update_traffic_lights();

    // Print the current state of the traffic lights
    print_traffic_lights();

    // Sleep for one second
    sleep(1);
  }

  return 0;
}