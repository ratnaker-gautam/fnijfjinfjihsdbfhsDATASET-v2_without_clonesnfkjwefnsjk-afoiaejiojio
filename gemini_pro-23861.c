//GEMINI-pro DATASET v1.0 Category: Smart home automation ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the smart home devices
typedef struct {
  char *name;
  int state; // 0 for off, 1 for on
} device;

// Create an array of devices
device devices[] = {
  {"Light 1", 0},
  {"Light 2", 0},
  {"Fan", 0},
  {"AC", 0},
  {"TV", 0}
};

// Get the number of devices
int num_devices = sizeof(devices) / sizeof(device);

// Define the commands
typedef enum {
  TURN_ON,
  TURN_OFF,
  TOGGLE,
  HELP
} command;

// Get the command from the user
command get_command(char *input) {
  if (strcmp(input, "turn on") == 0) {
    return TURN_ON;
  } else if (strcmp(input, "turn off") == 0) {
    return TURN_OFF;
  } else if (strcmp(input, "toggle") == 0) {
    return TOGGLE;
  } else if (strcmp(input, "help") == 0) {
    return HELP;
  } else {
    return -1;
  }
}

// Execute the command
void execute_command(command cmd, char *device_name) {
  int i;

  // Find the device
  for (i = 0; i < num_devices; i++) {
    if (strcmp(devices[i].name, device_name) == 0) {
      break;
    }
  }

  // Check if the device was found
  if (i == num_devices) {
    printf("Device not found.\n");
    return;
  }

  // Execute the command
  switch (cmd) {
    case TURN_ON:
      devices[i].state = 1;
      printf("Turning on %s.\n", devices[i].name);
      break;
    case TURN_OFF:
      devices[i].state = 0;
      printf("Turning off %s.\n", devices[i].name);
      break;
    case TOGGLE:
      devices[i].state = !devices[i].state;
      printf("Toggling %s.\n", devices[i].name);
      break;
    case HELP:
      printf("Available commands:\n");
      printf("  turn on <device name>\n");
      printf("  turn off <device name>\n");
      printf("  toggle <device name>\n");
      printf("  help\n");
      break;
  }
}

// Main function
int main() {
  char input[100];
  command cmd;
  char device_name[100];

  // Welcome the user
  printf("Welcome to the Smart Home Automation System!\n");

  // Get the user input
  while (1) {
    printf("> ");
    fgets(input, sizeof(input), stdin);

    // Parse the input
    cmd = get_command(input);
    if (cmd == -1) {
      printf("Invalid command.\n");
      continue;
    }

    // Get the device name
    sscanf(input, "%*s %s", device_name);

    // Execute the command
    execute_command(cmd, device_name);
  }

  return 0;
}