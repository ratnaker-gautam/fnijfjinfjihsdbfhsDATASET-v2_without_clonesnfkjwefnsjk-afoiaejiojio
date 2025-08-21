//GEMINI-pro DATASET v1.0 Category: Smart home light control ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

// Define the maximum number of lights
#define MAX_LIGHTS 10

// Define the light states
#define LIGHT_OFF 0
#define LIGHT_ON 1

// Define the light commands
#define CMD_SET_LIGHT 0
#define CMD_GET_LIGHT 1
#define CMD_TOGGLE_LIGHT 2

// Define the light status message
#define STATUS_OK "OK"
#define STATUS_ERROR "ERROR"

// Define the light control structure
typedef struct {
  int id;
  int state;
} light_control_t;

// Define the light control array
light_control_t lights[MAX_LIGHTS];

// Initialize the light control array
void init_lights() {
  for (int i = 0; i < MAX_LIGHTS; i++) {
    lights[i].id = i;
    lights[i].state = LIGHT_OFF;
  }
}

// Set the state of a light
int set_light(int id, int state) {
  if (id < 0 || id >= MAX_LIGHTS) {
    return -1;
  }

  lights[id].state = state;

  return 0;
}

// Get the state of a light
int get_light(int id) {
  if (id < 0 || id >= MAX_LIGHTS) {
    return -1;
  }

  return lights[id].state;
}

// Toggle the state of a light
int toggle_light(int id) {
  if (id < 0 || id >= MAX_LIGHTS) {
    return -1;
  }

  lights[id].state = !lights[id].state;

  return 0;
}

// Process a light control command
int process_command(char *command) {
  char *cmd, *arg1, *arg2;

  // Parse the command
  cmd = strtok(command, " ");
  arg1 = strtok(NULL, " ");
  arg2 = strtok(NULL, " ");

  // Check the command
  if (strcmp(cmd, "set_light") == 0) {
    return set_light(atoi(arg1), atoi(arg2));
  } else if (strcmp(cmd, "get_light") == 0) {
    return get_light(atoi(arg1));
  } else if (strcmp(cmd, "toggle_light") == 0) {
    return toggle_light(atoi(arg1));
  } else {
    return -1;
  }
}

// Main function
int main() {
  char command[100];

  // Initialize the light control array
  init_lights();

  // Main loop
  while (1) {
    // Get a command from the user
    printf("> ");
    fgets(command, 100, stdin);

    // Process the command
    int result = process_command(command);

    // Print the result
    if (result == 0) {
      printf("%s\n", STATUS_OK);
    } else {
      printf("%s\n", STATUS_ERROR);
    }
  }

  return 0;
}