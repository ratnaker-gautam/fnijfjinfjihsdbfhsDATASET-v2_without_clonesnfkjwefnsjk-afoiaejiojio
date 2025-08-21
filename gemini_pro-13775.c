//GEMINI-pro DATASET v1.0 Category: Smart home light control ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of lights
#define MAX_LIGHTS 10

// Define the state of a light
typedef enum {
  OFF,
  ON
} light_state_t;

// Define the structure of a light
typedef struct {
  char *name;
  light_state_t state;
} light_t;

// Create an array of lights
light_t lights[MAX_LIGHTS];

// Initialize the lights
void init_lights() {
  for (int i = 0; i < MAX_LIGHTS; i++) {
    lights[i].name = NULL;
    lights[i].state = OFF;
  }
}

// Add a light to the array
void add_light(char *name) {
  for (int i = 0; i < MAX_LIGHTS; i++) {
    if (lights[i].name == NULL) {
      lights[i].name = strdup(name);
      lights[i].state = OFF;
      break;
    }
  }
}

// Turn on a light
void turn_on_light(char *name) {
  for (int i = 0; i < MAX_LIGHTS; i++) {
    if (strcmp(lights[i].name, name) == 0) {
      lights[i].state = ON;
      break;
    }
  }
}

// Turn off a light
void turn_off_light(char *name) {
  for (int i = 0; i < MAX_LIGHTS; i++) {
    if (strcmp(lights[i].name, name) == 0) {
      lights[i].state = OFF;
      break;
    }
  }
}

// Get the state of a light
light_state_t get_light_state(char *name) {
  for (int i = 0; i < MAX_LIGHTS; i++) {
    if (strcmp(lights[i].name, name) == 0) {
      return lights[i].state;
    }
  }
  return -1;
}

// Print the state of all lights
void print_lights() {
  for (int i = 0; i < MAX_LIGHTS; i++) {
    if (lights[i].name != NULL) {
      printf("%s: %s\n", lights[i].name, lights[i].state == ON ? "ON" : "OFF");
    }
  }
}

// Main function
int main() {
  // Initialize the lights
  init_lights();

  // Add some lights
  add_light("Living Room");
  add_light("Kitchen");
  add_light("Bedroom");

  // Turn on the Living Room light
  turn_on_light("Living Room");

  // Turn off the Kitchen light
  turn_off_light("Kitchen");

  // Print the state of all lights
  print_lights();

  return 0;
}