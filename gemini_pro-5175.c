//GEMINI-pro DATASET v1.0 Category: Smart home light control ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of lights
#define MAX_LIGHTS 10

// Define the light states
#define LIGHT_OFF 0
#define LIGHT_ON 1

// Define the light commands
#define CMD_ON "on"
#define CMD_OFF "off"
#define CMD_TOGGLE "toggle"

// Define the light status
struct light {
  int state;
  char *name;
};

// Define the smart home
struct smart_home {
  struct light lights[MAX_LIGHTS];
  int num_lights;
};

// Function to initialize the smart home
void init_smart_home(struct smart_home *home) {
  home->num_lights = 0;
}

// Function to add a light to the smart home
void add_light(struct smart_home *home, char *name) {
  if (home->num_lights >= MAX_LIGHTS) {
    printf("Error: Too many lights\n");
    return;
  }

  home->lights[home->num_lights].state = LIGHT_OFF;
  home->lights[home->num_lights].name = name;
  home->num_lights++;
}

// Function to get the light by name
struct light *get_light(struct smart_home *home, char *name) {
  for (int i = 0; i < home->num_lights; i++) {
    if (strcmp(home->lights[i].name, name) == 0) {
      return &home->lights[i];
    }
  }

  return NULL;
}

// Function to execute a command on a light
void execute_command(struct light *light, char *command) {
  if (strcmp(command, CMD_ON) == 0) {
    light->state = LIGHT_ON;
  } else if (strcmp(command, CMD_OFF) == 0) {
    light->state = LIGHT_OFF;
  } else if (strcmp(command, CMD_TOGGLE) == 0) {
    light->state = !light->state;
  } else {
    printf("Error: Invalid command\n");
  }
}

// Function to print the status of the smart home
void print_smart_home(struct smart_home *home) {
  for (int i = 0; i < home->num_lights; i++) {
    printf("%s: %s\n", home->lights[i].name, home->lights[i].state == LIGHT_ON ? "on" : "off");
  }
}

int main() {
  // Initialize the smart home
  struct smart_home home;
  init_smart_home(&home);

  // Add some lights to the smart home
  add_light(&home, "kitchen");
  add_light(&home, "living room");
  add_light(&home, "bedroom");

  // Execute some commands on the lights
  execute_command(get_light(&home, "kitchen"), CMD_ON);
  execute_command(get_light(&home, "living room"), CMD_TOGGLE);
  execute_command(get_light(&home, "bedroom"), CMD_OFF);

  // Print the status of the smart home
  print_smart_home(&home);

  return 0;
}