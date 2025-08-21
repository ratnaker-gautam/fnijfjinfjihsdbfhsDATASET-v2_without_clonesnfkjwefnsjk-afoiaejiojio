//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: innovative
#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

// Create an enum to represent the different traffic light states
typedef enum {
  RED,
  YELLOW,
  GREEN
} traffic_light_state;

// Create a struct to represent a traffic light
typedef struct {
  traffic_light_state state;
  uint8_t duration; // The duration of the current state in seconds
} traffic_light;

// Create a function to initialize a traffic light
void init_traffic_light(traffic_light *light, traffic_light_state state, uint8_t duration) {
  light->state = state;
  light->duration = duration;
}

// Create a function to update the state of a traffic light
void update_traffic_light(traffic_light *light) {
  if (light->duration == 0) {
    // If the duration of the current state is 0, switch to the next state
    switch (light->state) {
      case RED:
        light->state = GREEN;
        light->duration = 30;
        break;
      case GREEN:
        light->state = YELLOW;
        light->duration = 5;
        break;
      case YELLOW:
        light->state = RED;
        light->duration = 20;
        break;
    }
  } else {
    // Otherwise, decrement the duration of the current state
    light->duration--;
  }
}

// Create a main function to test the traffic light controller
int main(void) {
  // Create a traffic light
  traffic_light light;
  init_traffic_light(&light, RED, 20);

  // Update the traffic light state until it reaches the GREEN state
  while (light.state != GREEN) {
    update_traffic_light(&light);
  }

  // Turn on the green light
  printf("The green light is on.\n");

  // Wait for the green light to turn off
  while (light.state != RED) {
    update_traffic_light(&light);
  }

  // Turn on the red light
  printf("The red light is on.\n");

  return 0;
}