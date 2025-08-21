//GEMINI-pro DATASET v1.0 Category: Smart home automation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROOMS 10

typedef struct {
  char *name;
  int temperature;
  int humidity;
  int light;
} room_t;

typedef enum {
  OFF,
  ON
} state_t;

typedef struct {
  char *name;
  state_t state;
  int value;
} device_t;

room_t rooms[MAX_ROOMS];
device_t devices[10];

int main() {
  // Initialize rooms
  for (int i = 0; i < MAX_ROOMS; i++) {
    rooms[i].name = malloc(10);
    sprintf(rooms[i].name, "Room %d", i + 1);
    rooms[i].temperature = 20 + rand() % 10;
    rooms[i].humidity = 50 + rand() % 20;
    rooms[i].light = 0;
  }

  // Initialize devices
  for (int i = 0; i < 10; i++) {
    devices[i].name = malloc(10);
    sprintf(devices[i].name, "Device %d", i + 1);
    devices[i].state = OFF;
    devices[i].value = 0;
  }

  // Main loop
  while (1) {
    // Check for user input
    char input[100];
    printf("> ");
    fgets(input, 100, stdin);

    // Parse input
    char *command = strtok(input, " ");
    char *argument = strtok(NULL, " ");

    // Execute command
    if (strcmp(command, "list") == 0) {
      // List rooms and devices
      printf("Rooms:\n");
      for (int i = 0; i < MAX_ROOMS; i++) {
        printf("  %s: %d°C, %d%% humidity, %d%% light\n", rooms[i].name, rooms[i].temperature, rooms[i].humidity, rooms[i].light);
      }
      printf("Devices:\n");
      for (int i = 0; i < 10; i++) {
        printf("  %s: %s, %d\n", devices[i].name, devices[i].state == ON ? "ON" : "OFF", devices[i].value);
      }
    } else if (strcmp(command, "set") == 0) {
      // Set device state or value
      char *device_name = strtok(argument, " ");
      char *device_state = strtok(NULL, " ");
      char *device_value = strtok(NULL, " ");

      int device_index = -1;
      for (int i = 0; i < 10; i++) {
        if (strcmp(devices[i].name, device_name) == 0) {
          device_index = i;
          break;
        }
      }

      if (device_index == -1) {
        printf("Invalid device name\n");
      } else {
        if (strcmp(device_state, "ON") == 0) {
          devices[device_index].state = ON;
        } else if (strcmp(device_state, "OFF") == 0) {
          devices[device_index].state = OFF;
        } else {
          printf("Invalid device state\n");
        }

        if (strcmp(device_value, "0") == 0 || strcmp(device_value, "1") == 0) {
          devices[device_index].value = atoi(device_value);
        } else {
          printf("Invalid device value\n");
        }
      }
    } else if (strcmp(command, "exit") == 0) {
      // Exit program
      break;
    } else {
      // Unknown command
      printf("Unknown command\n");
    }
  }

  // Free memory
  for (int i = 0; i < MAX_ROOMS; i++) {
    free(rooms[i].name);
  }
  for (int i = 0; i < 10; i++) {
    free(devices[i].name);
  }

  return 0;
}