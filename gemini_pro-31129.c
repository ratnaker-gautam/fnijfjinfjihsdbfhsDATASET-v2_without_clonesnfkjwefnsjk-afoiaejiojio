//GEMINI-pro DATASET v1.0 Category: Smart home light control ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// Define the maximum number of lights
#define MAX_LIGHTS 10

// Define the states of a light
#define LIGHT_OFF 0
#define LIGHT_ON 1

// Define the commands that can be sent to the lights
#define COMMAND_TURN_ON 1
#define COMMAND_TURN_OFF 2
#define COMMAND_GET_STATE 3

// Define the structure of a light
typedef struct {
  int id;
  char *name;
  int state;
} light_t;

// Define the structure of a smart home
typedef struct {
  light_t lights[MAX_LIGHTS];
  int num_lights;
} smart_home_t;

// Create a new smart home
smart_home_t *create_smart_home() {
  smart_home_t *smart_home = malloc(sizeof(smart_home_t));
  smart_home->num_lights = 0;
  return smart_home;
}

// Add a new light to the smart home
void add_light(smart_home_t *smart_home, int id, char *name) {
  if (smart_home->num_lights >= MAX_LIGHTS) {
    printf("Error: Cannot add more lights to the smart home.\n");
    return;
  }

  light_t *light = &smart_home->lights[smart_home->num_lights];
  light->id = id;
  light->name = strdup(name);
  light->state = LIGHT_OFF;
  smart_home->num_lights++;
}

// Get the state of a light
int get_light_state(smart_home_t *smart_home, int id) {
  for (int i = 0; i < smart_home->num_lights; i++) {
    light_t *light = &smart_home->lights[i];
    if (light->id == id) {
      return light->state;
    }
  }

  printf("Error: Light with ID %d not found.\n", id);
  return -1;
}

// Set the state of a light
void set_light_state(smart_home_t *smart_home, int id, int state) {
  for (int i = 0; i < smart_home->num_lights; i++) {
    light_t *light = &smart_home->lights[i];
    if (light->id == id) {
      light->state = state;
      return;
    }
  }

  printf("Error: Light with ID %d not found.\n", id);
}

// Process a command
void process_command(smart_home_t *smart_home, int command, int id) {
  switch (command) {
    case COMMAND_TURN_ON:
      set_light_state(smart_home, id, LIGHT_ON);
      printf("Light %d turned on.\n", id);
      break;

    case COMMAND_TURN_OFF:
      set_light_state(smart_home, id, LIGHT_OFF);
      printf("Light %d turned off.\n", id);
      break;

    case COMMAND_GET_STATE:
      int state = get_light_state(smart_home, id);
      if (state == LIGHT_ON) {
        printf("Light %d is on.\n", id);
      } else if (state == LIGHT_OFF) {
        printf("Light %d is off.\n", id);
      } else {
        printf("Error: Light %d not found.\n", id);
      }
      break;

    default:
      printf("Error: Invalid command.\n");
      break;
  }
}

// Print the status of the smart home
void print_smart_home_status(smart_home_t *smart_home) {
  printf("Smart Home Status:\n");
  for (int i = 0; i < smart_home->num_lights; i++) {
    light_t *light = &smart_home->lights[i];
    printf("Light %d: %s (%s)\n", light->id, light->name, light->state ? "ON" : "OFF");
  }
}

// Free the memory allocated by the smart home
void free_smart_home(smart_home_t *smart_home) {
  for (int i = 0; i < smart_home->num_lights; i++) {
    light_t *light = &smart_home->lights[i];
    free(light->name);
  }
  free(smart_home);
}

// Main function
int main() {
  // Create a new smart home
  smart_home_t *smart_home = create_smart_home();

  // Add some lights to the smart home
  add_light(smart_home, 1, "Kitchen Light");
  add_light(smart_home, 2, "Living Room Light");
  add_light(smart_home, 3, "Bedroom Light");

  // Process some commands
  process_command(smart_home, COMMAND_TURN_ON, 1);
  process_command(smart_home, COMMAND_TURN_OFF, 2);
  process_command(smart_home, COMMAND_GET_STATE, 3);

  // Print the status of the smart home
  print_smart_home_status(smart_home);

  // Free the memory allocated by the smart home
  free_smart_home(smart_home);

  return 0;
}