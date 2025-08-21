//Code Llama-13B DATASET v1.0 Category: Smart home automation ; Style: happy
#include <stdio.h>
  #include <stdlib.h>
  #include <string.h>
  #include <stdbool.h>

  // Define constants
  #define NUM_ROOMS 5
  #define NUM_DEVICES_PER_ROOM 3
  #define MAX_DEVICE_NAME_LEN 10

  // Define structs
  typedef struct {
    char name[MAX_DEVICE_NAME_LEN];
    bool is_on;
  } device_t;

  typedef struct {
    char name[MAX_DEVICE_NAME_LEN];
    device_t devices[NUM_DEVICES_PER_ROOM];
  } room_t;

  // Define functions
  void turn_on_device(device_t *device) {
    device->is_on = true;
  }

  void turn_off_device(device_t *device) {
    device->is_on = false;
  }

  void turn_on_room(room_t *room) {
    for (int i = 0; i < NUM_DEVICES_PER_ROOM; i++) {
      turn_on_device(&room->devices[i]);
    }
  }

  void turn_off_room(room_t *room) {
    for (int i = 0; i < NUM_DEVICES_PER_ROOM; i++) {
      turn_off_device(&room->devices[i]);
    }
  }

  int main() {
    // Initialize rooms
    room_t rooms[NUM_ROOMS];
    for (int i = 0; i < NUM_ROOMS; i++) {
      sprintf(rooms[i].name, "Room %d", i + 1);
      for (int j = 0; j < NUM_DEVICES_PER_ROOM; j++) {
        sprintf(rooms[i].devices[j].name, "Device %d", j + 1);
        rooms[i].devices[j].is_on = false;
      }
    }

    // Turn on the living room
    turn_on_room(&rooms[0]);

    // Turn off the kitchen
    turn_off_room(&rooms[1]);

    // Turn on the bedroom
    turn_on_room(&rooms[2]);

    // Print the current state of the smart home
    for (int i = 0; i < NUM_ROOMS; i++) {
      printf("%s:\n", rooms[i].name);
      for (int j = 0; j < NUM_DEVICES_PER_ROOM; j++) {
        printf("  %s: %s\n", rooms[i].devices[j].name,
                            rooms[i].devices[j].is_on ? "on" : "off");
      }
    }

    return 0;
  }