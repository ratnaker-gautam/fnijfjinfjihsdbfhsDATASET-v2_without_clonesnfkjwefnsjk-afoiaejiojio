//GEMINI-pro DATASET v1.0 Category: Smart home automation ; Style: irregular
/*
 * Welcome to my chaotic smart home automation system!
 * This is a work in progress, so expect the unexpected.
 */

// Let's include some necessary libraries.
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// We have some cool devices that we need to define.
typedef struct {
  char name[20];
  int state; // 0 - off, 1 - on
} Device;

// Some global variables for our home's status.
int num_devices = 5;
Device devices[5];

// Initialize the devices with some random names and states.
void init_devices() {
  srand(time(NULL));
  for (int i = 0; i < num_devices; i++) {
    sprintf(devices[i].name, "Device%d", i);
    devices[i].state = rand() % 2;
  }
}

// Print the status of all the devices.
void print_devices() {
  printf("**Current Device Status**\n");
  for (int i = 0; i < num_devices; i++) {
    printf("%s: %s\n", devices[i].name,
           devices[i].state ? "On" : "Off");
  }
}

// Randomly toggle the states of some devices.
void chaos_mode() {
  for (int i = 0; i < num_devices; i++) {
    if (rand() % 2) {
      devices[i].state = !devices[i].state;
    }
  }
}

int main() {
  // Let's get this party started!
  init_devices();
  print_devices();

  // Now, let's introduce some chaos!
  for (int i = 0; i < 10; i++) {
    chaos_mode();
    print_devices();
  }

  return 0;
}