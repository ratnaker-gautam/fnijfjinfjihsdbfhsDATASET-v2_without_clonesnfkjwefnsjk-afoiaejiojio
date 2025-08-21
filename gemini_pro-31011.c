//GEMINI-pro DATASET v1.0 Category: Smart home automation ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of devices
#define MAX_DEVICES 10

// Define the device types
typedef enum {
  TYPE_LIGHT,
  TYPE_FAN,
  TYPE_AC,
  TYPE_TV
} device_type;

// Define the device states
typedef enum {
  STATE_OFF,
  STATE_ON
} device_state;

// Define the device structure
typedef struct {
  char name[20];
  device_type type;
  device_state state;
} device;

// Create an array of devices
device devices[MAX_DEVICES];

// Initialize the devices
void initialize_devices() {
  for (int i = 0; i < MAX_DEVICES; i++) {
    strcpy(devices[i].name, "");
    devices[i].type = TYPE_LIGHT;
    devices[i].state = STATE_OFF;
  }
}

// Add a device
void add_device(char *name, device_type type) {
  for (int i = 0; i < MAX_DEVICES; i++) {
    if (strcmp(devices[i].name, "") == 0) {
      strcpy(devices[i].name, name);
      devices[i].type = type;
      devices[i].state = STATE_OFF;
      break;
    }
  }
}

// Delete a device
void delete_device(char *name) {
  for (int i = 0; i < MAX_DEVICES; i++) {
    if (strcmp(devices[i].name, name) == 0) {
      strcpy(devices[i].name, "");
      devices[i].type = TYPE_LIGHT;
      devices[i].state = STATE_OFF;
      break;
    }
  }
}

// Turn on a device
void turn_on_device(char *name) {
  for (int i = 0; i < MAX_DEVICES; i++) {
    if (strcmp(devices[i].name, name) == 0) {
      devices[i].state = STATE_ON;
      break;
    }
  }
}

// Turn off a device
void turn_off_device(char *name) {
  for (int i = 0; i < MAX_DEVICES; i++) {
    if (strcmp(devices[i].name, name) == 0) {
      devices[i].state = STATE_OFF;
      break;
    }
  }
}

// Get the state of a device
device_state get_device_state(char *name) {
  for (int i = 0; i < MAX_DEVICES; i++) {
    if (strcmp(devices[i].name, name) == 0) {
      return devices[i].state;
    }
  }

  return STATE_OFF;
}

// Print the devices
void print_devices() {
  printf("Devices:\n");
  for (int i = 0; i < MAX_DEVICES; i++) {
    if (strcmp(devices[i].name, "") != 0) {
      printf("%s: ", devices[i].name);
      switch (devices[i].type) {
        case TYPE_LIGHT:
          printf("Light");
          break;
        case TYPE_FAN:
          printf("Fan");
          break;
        case TYPE_AC:
          printf("AC");
          break;
        case TYPE_TV:
          printf("TV");
          break;
      }
      printf(", ");
      switch (devices[i].state) {
        case STATE_OFF:
          printf("Off");
          break;
        case STATE_ON:
          printf("On");
          break;
      }
      printf("\n");
    }
  }
}

// Main function
int main() {
  // Initialize the devices
  initialize_devices();

  // Add some devices
  add_device("Living Room Light", TYPE_LIGHT);
  add_device("Bedroom Fan", TYPE_FAN);
  add_device("Master Bedroom AC", TYPE_AC);
  add_device("Living Room TV", TYPE_TV);

  // Print the devices
  print_devices();

  // Turn on the living room light
  turn_on_device("Living Room Light");

  // Turn off the bedroom fan
  turn_off_device("Bedroom Fan");

  // Get the state of the master bedroom AC
  device_state state = get_device_state("Master Bedroom AC");

  // Print the state of the master bedroom AC
  printf("Master Bedroom AC is %s\n", state == STATE_ON ? "On" : "Off");

  return 0;
}