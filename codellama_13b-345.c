//Code Llama-13B DATASET v1.0 Category: Smart home light control ; Style: multivariable
// Smart Home Light Control Example Program

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define constants
#define MAX_LIGHTS 5
#define MAX_LEVELS 5

// Define data types
typedef struct {
  int id;
  char name[20];
  int level;
  int state;
} Light;

// Function prototypes
void print_lights(Light lights[], int num_lights);
void update_lights(Light lights[], int num_lights);
void change_light_level(Light lights[], int num_lights, int light_id, int level);

int main() {
  // Initialize light array
  Light lights[MAX_LIGHTS] = {
    {1, "Kitchen", 0, 0},
    {2, "Living Room", 0, 0},
    {3, "Bedroom", 0, 0},
    {4, "Hallway", 0, 0},
    {5, "Bathroom", 0, 0}
  };

  // Print initial state of lights
  print_lights(lights, MAX_LIGHTS);

  // Update light states
  update_lights(lights, MAX_LIGHTS);

  // Change light level
  change_light_level(lights, MAX_LIGHTS, 3, 4);

  // Print updated state of lights
  print_lights(lights, MAX_LIGHTS);

  return 0;
}

void print_lights(Light lights[], int num_lights) {
  for (int i = 0; i < num_lights; i++) {
    printf("Light %d: %s (Level: %d, State: %d)\n", lights[i].id, lights[i].name, lights[i].level, lights[i].state);
  }
}

void update_lights(Light lights[], int num_lights) {
  for (int i = 0; i < num_lights; i++) {
    if (lights[i].level > MAX_LEVELS) {
      lights[i].state = 0;
    } else {
      lights[i].state = 1;
    }
  }
}

void change_light_level(Light lights[], int num_lights, int light_id, int level) {
  for (int i = 0; i < num_lights; i++) {
    if (lights[i].id == light_id) {
      lights[i].level = level;
    }
  }
}