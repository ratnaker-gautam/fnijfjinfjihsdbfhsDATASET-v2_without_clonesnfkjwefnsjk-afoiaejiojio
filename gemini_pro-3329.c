//GEMINI-pro DATASET v1.0 Category: Smart home automation ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the surrealist commands.
#define SURREAL_CMD_1 "Open the doors to the void"
#define SURREAL_CMD_2 "Illuminate the darkness with dreams"
#define SURREAL_CMD_3 "Summon the spirits of the night"

// Define the smart home devices.
#define DEVICE_1 "lights"
#define DEVICE_2 "doors"
#define DEVICE_3 "thermostat"

// Define the surrealist actions.
#define ACTION_1 "turn on"
#define ACTION_2 "turn off"
#define ACTION_3 "set temperature to"

// Generate a random surrealist command.
char* generate_surreal_cmd() {
  int cmd = rand() % 3;
  switch (cmd) {
    case 0:
      return SURREAL_CMD_1;
    case 1:
      return SURREAL_CMD_2;
    case 2:
      return SURREAL_CMD_3;
  }
  return NULL;
}

// Execute a surrealist command.
void execute_surreal_cmd(char* cmd) {
  if (strcmp(cmd, SURREAL_CMD_1) == 0) {
    printf("The doors to the void have been opened.\n");
  } else if (strcmp(cmd, SURREAL_CMD_2) == 0) {
    printf("The darkness has been illuminated with dreams.\n");
  } else if (strcmp(cmd, SURREAL_CMD_3) == 0) {
    printf("The spirits of the night have been summoned.\n");
  }
}

// Generate a random smart home device.
char* generate_device() {
  int device = rand() % 3;
  switch (device) {
    case 0:
      return DEVICE_1;
    case 1:
      return DEVICE_2;
    case 2:
      return DEVICE_3;
  }
  return NULL;
}

// Execute a smart home action.
void execute_action(char* device, char* action) {
  if (strcmp(device, DEVICE_1) == 0) {
    if (strcmp(action, ACTION_1) == 0) {
      printf("The lights have been turned on.\n");
    } else if (strcmp(action, ACTION_2) == 0) {
      printf("The lights have been turned off.\n");
    }
  } else if (strcmp(device, DEVICE_2) == 0) {
    if (strcmp(action, ACTION_1) == 0) {
      printf("The doors have been opened.\n");
    } else if (strcmp(action, ACTION_2) == 0) {
      printf("The doors have been closed.\n");
    }
  } else if (strcmp(device, DEVICE_3) == 0) {
    if (strcmp(action, ACTION_3) == 0) {
      printf("The temperature has been set to %d degrees.\n", rand() % 100);
    }
  }
}

// Main function.
int main() {
  // Seed the random number generator.
  srand(time(NULL));

  // Generate a random surrealist command and execute it.
  char* cmd = generate_surreal_cmd();
  execute_surreal_cmd(cmd);

  // Generate a random smart home device and execute an action on it.
  char* device = generate_device();
  char* action = generate_surreal_cmd();
  execute_action(device, action);

  return 0;
}