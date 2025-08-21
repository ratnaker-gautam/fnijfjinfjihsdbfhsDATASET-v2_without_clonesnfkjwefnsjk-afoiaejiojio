//GEMINI-pro DATASET v1.0 Category: Smart home light control ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of lights that can be controlled
#define MAX_LIGHTS 10

// Define the possible states of a light
typedef enum {
  OFF,
  ON,
  DIMMED
} light_state;

// Define the structure of a light
typedef struct {
  int id;
  char *name;
  light_state state;
} light;

// Create an array of lights
light lights[MAX_LIGHTS];

// Initialize the lights
void init_lights() {
  for (int i = 0; i < MAX_LIGHTS; i++) {
    lights[i].id = i;
    lights[i].name = NULL;
    lights[i].state = OFF;
  }
}

// Print the current state of the lights
void print_lights() {
  printf("Current state of the lights:\n");
  for (int i = 0; i < MAX_LIGHTS; i++) {
    printf("Light %d: %s\n", lights[i].id, lights[i].name);
    switch (lights[i].state) {
      case OFF:
        printf("  State: Off\n");
        break;
      case ON:
        printf("  State: On\n");
        break;
      case DIMMED:
        printf("  State: Dimmed\n");
        break;
    }
  }
}

// Turn on a light
void turn_on(int light_id) {
  if (light_id >= 0 && light_id < MAX_LIGHTS) {
    lights[light_id].state = ON;
    printf("Light %d turned on.\n", light_id);
  } else {
    printf("Invalid light ID.\n");
  }
}

// Turn off a light
void turn_off(int light_id) {
  if (light_id >= 0 && light_id < MAX_LIGHTS) {
    lights[light_id].state = OFF;
    printf("Light %d turned off.\n", light_id);
  } else {
    printf("Invalid light ID.\n");
  }
}

// Dim a light
void dim(int light_id) {
  if (light_id >= 0 && light_id < MAX_LIGHTS) {
    lights[light_id].state = DIMMED;
    printf("Light %d dimmed.\n", light_id);
  } else {
    printf("Invalid light ID.\n");
  }
}

// Get the state of a light
light_state get_state(int light_id) {
  if (light_id >= 0 && light_id < MAX_LIGHTS) {
    return lights[light_id].state;
  } else {
    printf("Invalid light ID.\n");
    return -1;
  }
}

// Set the name of a light
void set_name(int light_id, char *name) {
  if (light_id >= 0 && light_id < MAX_LIGHTS) {
    lights[light_id].name = name;
    printf("Light %d renamed to %s.\n", light_id, name);
  } else {
    printf("Invalid light ID.\n");
  }
}

// Get the name of a light
char *get_name(int light_id) {
  if (light_id >= 0 && light_id < MAX_LIGHTS) {
    return lights[light_id].name;
  } else {
    printf("Invalid light ID.\n");
    return NULL;
  }
}

// Main function
int main() {
  // Initialize the lights
  init_lights();

  // Print the initial state of the lights
  print_lights();

  // Turn on light 1
  turn_on(1);

  // Dim light 3
  dim(3);

  // Turn off light 0
  turn_off(0);

  // Set the name of light 2 to "Living Room"
  set_name(2, "Living Room");

  // Print the updated state of the lights
  print_lights();

  return 0;
}