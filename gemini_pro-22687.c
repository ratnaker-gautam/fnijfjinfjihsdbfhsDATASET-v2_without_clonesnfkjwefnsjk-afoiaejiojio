//GEMINI-pro DATASET v1.0 Category: Smart home automation ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of devices that can be controlled by the smart home automation system
#define MAX_DEVICES 10

// Define the possible states of a device
#define DEVICE_STATE_OFF 0
#define DEVICE_STATE_ON 1

// Define the possible types of devices
#define DEVICE_TYPE_LIGHT 0
#define DEVICE_TYPE_FAN 1
#define DEVICE_TYPE_THERMOSTAT 2

// Define the data structure that represents a device
typedef struct {
  char name[32];
  int type;
  int state;
  int value;
} device_t;

// Define the data structure that represents the smart home automation system
typedef struct {
  device_t devices[MAX_DEVICES];
  int num_devices;
} smart_home_automation_system_t;

// Create a new smart home automation system
smart_home_automation_system_t *smart_home_automation_system_new() {
  smart_home_automation_system_t *system = malloc(sizeof(smart_home_automation_system_t));
  if (system == NULL) {
    return NULL;
  }

  system->num_devices = 0;

  return system;
}

// Free the memory allocated for a smart home automation system
void smart_home_automation_system_free(smart_home_automation_system_t *system) {
  if (system == NULL) {
    return;
  }

  free(system);
}

// Add a new device to a smart home automation system
int smart_home_automation_system_add_device(smart_home_automation_system_t *system, device_t *device) {
  if (system == NULL || device == NULL) {
    return -1;
  }

  if (system->num_devices >= MAX_DEVICES) {
    return -1;
  }

  system->devices[system->num_devices++] = *device;

  return 0;
}

// Remove a device from a smart home automation system
int smart_home_automation_system_remove_device(smart_home_automation_system_t *system, int index) {
  if (system == NULL || index < 0 || index >= system->num_devices) {
    return -1;
  }

  for (int i = index; i < system->num_devices - 1; i++) {
    system->devices[i] = system->devices[i + 1];
  }

  system->num_devices--;

  return 0;
}

// Get the device at a specific index in a smart home automation system
device_t *smart_home_automation_system_get_device(smart_home_automation_system_t *system, int index) {
  if (system == NULL || index < 0 || index >= system->num_devices) {
    return NULL;
  }

  return &system->devices[index];
}

// Turn a device on or off
int smart_home_automation_system_set_device_state(smart_home_automation_system_t *system, int index, int state) {
  if (system == NULL || index < 0 || index >= system->num_devices) {
    return -1;
  }

  if (state != DEVICE_STATE_OFF && state != DEVICE_STATE_ON) {
    return -1;
  }

  system->devices[index].state = state;

  return 0;
}

// Get the state of a device
int smart_home_automation_system_get_device_state(smart_home_automation_system_t *system, int index) {
  if (system == NULL || index < 0 || index >= system->num_devices) {
    return -1;
  }

  return system->devices[index].state;
}

// Set the value of a device
int smart_home_automation_system_set_device_value(smart_home_automation_system_t *system, int index, int value) {
  if (system == NULL || index < 0 || index >= system->num_devices) {
    return -1;
  }

  if (value < 0 || value > 100) {
    return -1;
  }

  system->devices[index].value = value;

  return 0;
}

// Get the value of a device
int smart_home_automation_system_get_device_value(smart_home_automation_system_t *system, int index) {
  if (system == NULL || index < 0 || index >= system->num_devices) {
    return -1;
  }

  return system->devices[index].value;
}

// Print the status of a smart home automation system
void smart_home_automation_system_print_status(smart_home_automation_system_t *system) {
  if (system == NULL) {
    return;
  }

  printf("Smart Home Automation System Status:\n");
  for (int i = 0; i < system->num_devices; i++) {
    device_t *device = smart_home_automation_system_get_device(system, i);
    printf("  - %s: %s, %s, %d%%\n", device->name, device->type == DEVICE_TYPE_LIGHT ? "Light" : (device->type == DEVICE_TYPE_FAN ? "Fan" : "Thermostat"), device->state == DEVICE_STATE_ON ? "On" : "Off", device->value);
  }
}

// Main function
int main() {
  // Create a new smart home automation system
  smart_home_automation_system_t *system = smart_home_automation_system_new();

  // Add some devices to the system
  device_t living_room_light = {"Living Room Light", DEVICE_TYPE_LIGHT, DEVICE_STATE_OFF, 0};
  smart_home_automation_system_add_device(system, &living_room_light);

  device_t kitchen_fan = {"Kitchen Fan", DEVICE_TYPE_FAN, DEVICE_STATE_OFF, 0};
  smart_home_automation_system_add_device(system, &kitchen_fan);

  device_t bedroom_thermostat = {"Bedroom Thermostat", DEVICE_TYPE_THERMOSTAT, DEVICE_STATE_ON, 70};
  smart_home_automation_system_add_device(system, &bedroom_thermostat);

  // Print the status of the system
  smart_home_automation_system_print_status(system);

  // Turn on the living room light
  smart_home_automation_system_set_device_state(system, 0, DEVICE_STATE_ON);

  // Turn up the bedroom thermostat
  smart_home_automation_system_set_device_value(system, 2, 72);

  // Print the status of the system again
  smart_home_automation_system_print_status(system);

  // Free the memory allocated for the system
  smart_home_automation_system_free(system);

  return 0;
}