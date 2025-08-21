//GEMINI-pro DATASET v1.0 Category: Smart home automation ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define the number of devices and their types
#define NUM_DEVICES 5
typedef enum { LIGHT, FAN, THERMOSTAT, DOOR, CAMERA } device_type;

// Define the structure of a device
typedef struct {
  char *name;
  device_type type;
  int status;  // 0: off, 1: on
} device;

// Create an array of devices
device devices[NUM_DEVICES] = {
  { "Living Room Light", LIGHT, 0 },
  { "Bedroom Fan", FAN, 0 },
  { "Thermostat", THERMOSTAT, 21 },  // Temperature in Celsius
  { "Front Door", DOOR, 0 },          // 0: closed, 1: open
  { "Security Camera", CAMERA, 0 },    // 0: off, 1: on
};

// Function to print the status of all devices
void print_devices() {
  for (int i = 0; i < NUM_DEVICES; i++) {
    printf("%s: ", devices[i].name);
    switch (devices[i].type) {
      case LIGHT:
        printf(devices[i].status == 0 ? "Off\n" : "On\n");
        break;
      case FAN:
        printf(devices[i].status == 0 ? "Off\n" : "On\n");
        break;
      case THERMOSTAT:
        printf("Temperature: %d\n", devices[i].status);
        break;
      case DOOR:
        printf(devices[i].status == 0 ? "Closed\n" : "Open\n");
        break;
      case CAMERA:
        printf(devices[i].status == 0 ? "Off\n" : "On\n");
        break;
    }
  }
}

// Function to simulate a button press
void button_press(int device_index) {
  // Check if the device index is valid
  if (device_index < 0 || device_index >= NUM_DEVICES) {
    printf("Invalid device index\n");
    return;
  }

  // Toggle the status of the device
  devices[device_index].status = !devices[device_index].status;

  // Print the new status of the device
  print_devices();
}

// Function to simulate a motion detection
void motion_detected() {
  // Turn on the security camera
  devices[4].status = 1;  // Index 4 is the security camera

  // Print the new status of the security camera
  print_devices();
}

// Function to simulate a temperature change
void temperature_changed(int new_temperature) {
  // Update the thermostat temperature
  devices[2].status = new_temperature;  // Index 2 is the thermostat

  // Print the new status of the thermostat
  print_devices();
}

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Start the smart home simulation
  while (1) {
    // Simulate a button press on a random device
    button_press(rand() % NUM_DEVICES);

    // Simulate a motion detection every 10 seconds
    if (rand() % 10 == 0) {
      motion_detected();
    }

    // Simulate a temperature change every 30 seconds
    if (rand() % 30 == 0) {
      temperature_changed(rand() % 30);
    }

    // Sleep for 1 second
    sleep(1);
  }

  return 0;
}