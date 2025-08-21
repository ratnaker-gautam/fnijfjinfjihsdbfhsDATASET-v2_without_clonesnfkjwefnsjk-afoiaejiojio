//Code Llama-13B DATASET v1.0 Category: Traffic Light Controller ; Style: configurable
/*
 * Traffic Light Controller Example Program
 *
 * This program simulates a traffic light controller with configurable
 * time intervals for each light.
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the light states
#define RED 0
#define YELLOW 1
#define GREEN 2

// Define the light states with their corresponding time intervals
#define RED_TIME 10
#define YELLOW_TIME 3
#define GREEN_TIME 10

// Define the number of lights
#define NUM_LIGHTS 4

// Define the light states for each light
int light_states[NUM_LIGHTS];

// Define the time elapsed for each light
int time_elapsed[NUM_LIGHTS];

// Define the current light index
int current_light_index = 0;

// Define the light display function
void display_lights() {
  printf("Current light index: %d\n", current_light_index);
  printf("Light states: ");
  for (int i = 0; i < NUM_LIGHTS; i++) {
    printf("%d ", light_states[i]);
  }
  printf("\n");
}

// Define the light update function
void update_lights() {
  // Update the time elapsed for each light
  for (int i = 0; i < NUM_LIGHTS; i++) {
    time_elapsed[i]++;
  }

  // Update the current light state
  if (time_elapsed[current_light_index] >= GREEN_TIME) {
    light_states[current_light_index] = GREEN;
    time_elapsed[current_light_index] = 0;
  } else if (time_elapsed[current_light_index] >= YELLOW_TIME) {
    light_states[current_light_index] = YELLOW;
    time_elapsed[current_light_index] = 0;
  } else {
    light_states[current_light_index] = RED;
    time_elapsed[current_light_index] = 0;
  }

  // Update the current light index
  current_light_index++;
  if (current_light_index >= NUM_LIGHTS) {
    current_light_index = 0;
  }
}

// Define the main function
int main() {
  // Initialize the light states and time elapsed
  for (int i = 0; i < NUM_LIGHTS; i++) {
    light_states[i] = RED;
    time_elapsed[i] = 0;
  }

  // Start the light display and update loops
  while (1) {
    display_lights();
    update_lights();
    sleep(1);
  }

  return 0;
}