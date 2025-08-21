//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

// Define the traffic light states
#define RED 1
#define YELLOW 2
#define GREEN 3

// Define the traffic light colors
#define RED_COLOR "Red"
#define YELLOW_COLOR "Yellow"
#define GREEN_COLOR "Green"

// Define the traffic light timings
#define RED_TIME 10
#define YELLOW_TIME 5
#define GREEN_TIME 15

// Define the number of traffic lights
#define NUM_TRAFFIC_LIGHTS 3

// Define the traffic light states
int traffic_light_states[NUM_TRAFFIC_LIGHTS];

// Define the traffic light colors
char *traffic_light_colors[NUM_TRAFFIC_LIGHTS];

// Define the traffic light timings
int traffic_light_timings[NUM_TRAFFIC_LIGHTS];

// Initialize the traffic light states
void init_traffic_lights() {
  for (int i = 0; i < NUM_TRAFFIC_LIGHTS; i++) {
    traffic_light_states[i] = RED;
  }
}

// Update the traffic light states
void update_traffic_lights() {
  for (int i = 0; i < NUM_TRAFFIC_LIGHTS; i++) {
    if (traffic_light_states[i] == RED) {
      traffic_light_states[i] = GREEN;
    } else if (traffic_light_states[i] == YELLOW) {
      traffic_light_states[i] = RED;
    } else if (traffic_light_states[i] == GREEN) {
      traffic_light_states[i] = YELLOW;
    }
  }
}

// Get the traffic light color
char *get_traffic_light_color(int state) {
  switch (state) {
    case RED:
      return RED_COLOR;
    case YELLOW:
      return YELLOW_COLOR;
    case GREEN:
      return GREEN_COLOR;
    default:
      return "Unknown";
  }
}

// Get the traffic light timing
int get_traffic_light_timing(int state) {
  switch (state) {
    case RED:
      return RED_TIME;
    case YELLOW:
      return YELLOW_TIME;
    case GREEN:
      return GREEN_TIME;
    default:
      return 0;
  }
}

// Print the traffic light status
void print_traffic_light_status() {
  for (int i = 0; i < NUM_TRAFFIC_LIGHTS; i++) {
    printf("Traffic light %d: %s (%d seconds remaining)\n", i + 1, get_traffic_light_color(traffic_light_states[i]), get_traffic_light_timing(traffic_light_states[i]));
  }
}

// Main function
int main() {
  // Initialize the traffic lights
  init_traffic_lights();

  // Update the traffic lights
  while (1) {
    update_traffic_lights();

    // Print the traffic light status
    print_traffic_light_status();

    // Sleep for 1 second
    sleep(1);
  }

  return 0;
}