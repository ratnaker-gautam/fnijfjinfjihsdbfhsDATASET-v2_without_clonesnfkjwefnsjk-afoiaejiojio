//GEMINI-pro DATASET v1.0 Category: Smart home light control ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// Define the maximum number of lights
#define MAX_LIGHTS 10

// Create a struct to represent a light
typedef struct light {
  int id;
  char *name;
  bool is_on;
} light_t;

// Create an array of lights
light_t lights[MAX_LIGHTS];

// Initialize the lights
void init_lights() {
  for (int i = 0; i < MAX_LIGHTS; i++) {
    lights[i].id = i;
    lights[i].name = NULL;
    lights[i].is_on = false;
  }
}

// Get a light by its ID
light_t *get_light(int id) {
  for (int i = 0; i < MAX_LIGHTS; i++) {
    if (lights[i].id == id) {
      return &lights[i];
    }
  }

  return NULL;
}

// Turn on a light
void turn_on(int id) {
  light_t *light = get_light(id);

  if (light != NULL) {
    light->is_on = true;
  }
}

// Turn off a light
void turn_off(int id) {
  light_t *light = get_light(id);

  if (light != NULL) {
    light->is_on = false;
  }
}

// Get the status of a light
bool get_status(int id) {
  light_t *light = get_light(id);

  if (light != NULL) {
    return light->is_on;
  }

  return false;
}

// Main function
int main() {
  // Initialize the lights
  init_lights();

  // Turn on light 1
  turn_on(1);

  // Turn off light 2
  turn_off(2);

  // Get the status of light 3
  bool status = get_status(3);

  // Print the status of light 3
  printf("Light 3 is %s\n", status ? "on" : "off");

  return 0;
}