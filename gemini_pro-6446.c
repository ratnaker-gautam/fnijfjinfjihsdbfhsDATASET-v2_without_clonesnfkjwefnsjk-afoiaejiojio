//GEMINI-pro DATASET v1.0 Category: Smart home automation ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// Define the maximum number of devices
#define MAX_DEVICES 10

// Define the device types
#define TYPE_LIGHT 1
#define TYPE_DOOR 2
#define TYPE_SENSOR 3

// Define the device states
#define STATE_ON 1
#define STATE_OFF 0

// Define the device commands
#define COMMAND_TURN_ON 1
#define COMMAND_TURN_OFF 2
#define COMMAND_OPEN 3
#define COMMAND_CLOSE 4

// Define the device data structure
typedef struct device {
  int id;
  int type;
  int state;
  char *name;
} device;

// Create an array of devices
device devices[MAX_DEVICES];

// Initialize the devices
void init_devices() {
  for (int i = 0; i < MAX_DEVICES; i++) {
    devices[i].id = i;
    devices[i].type = TYPE_LIGHT;
    devices[i].state = STATE_OFF;
    devices[i].name = NULL;
  }
}

// Get a device by its ID
device *get_device_by_id(int id) {
  for (int i = 0; i < MAX_DEVICES; i++) {
    if (devices[i].id == id) {
      return &devices[i];
    }
  }

  return NULL;
}

// Get a device by its name
device *get_device_by_name(char *name) {
  for (int i = 0; i < MAX_DEVICES; i++) {
    if (strcmp(devices[i].name, name) == 0) {
      return &devices[i];
    }
  }

  return NULL;
}

// Turn on a device
void turn_on_device(device *device) {
  device->state = STATE_ON;
  printf("Device %s turned on.\n", device->name);
}

// Turn off a device
void turn_off_device(device *device) {
  device->state = STATE_OFF;
  printf("Device %s turned off.\n", device->name);
}

// Open a door
void open_door(device *device) {
  device->state = STATE_ON;
  printf("Door %s opened.\n", device->name);
}

// Close a door
void close_door(device *device) {
  device->state = STATE_OFF;
  printf("Door %s closed.\n", device->name);
}

// Main function
int main() {
  // Initialize the devices
  init_devices();

  // Create a light device
  device *light1 = get_device_by_id(0);
  light1->name = "Light 1";

  // Create a door device
  device *door1 = get_device_by_id(1);
  door1->name = "Door 1";

  // Turn on the light
  turn_on_device(light1);

  // Open the door
  open_door(door1);

  // Close the door
  close_door(door1);

  // Turn off the light
  turn_off_device(light1);

  return 0;
}