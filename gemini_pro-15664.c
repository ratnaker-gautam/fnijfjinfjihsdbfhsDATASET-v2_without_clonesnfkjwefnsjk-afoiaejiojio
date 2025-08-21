//GEMINI-pro DATASET v1.0 Category: Drone Remote Control ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the drone's state machine states
enum drone_state {
  DRONE_STATE_IDLE,
  DRONE_STATE_TAKING_OFF,
  DRONE_STATE_HOVERING,
  DRONE_STATE_LANDING,
  DRONE_STATE_CRASHED
};

// Define the drone's control commands
enum drone_command {
  DRONE_COMMAND_TAKE_OFF,
  DRONE_COMMAND_HOVER,
  DRONE_COMMAND_LAND,
  DRONE_COMMAND_CRASH
};

// Define the drone's sensor data
struct drone_sensor_data {
  float altitude;
  float speed;
  float heading;
};

// Create a new drone
struct drone {
  enum drone_state state;
  struct drone_sensor_data sensor_data;
};

// Create a new drone remote control
struct drone_remote_control {
  enum drone_command command;
};

// Initialize the drone
void drone_init(struct drone *drone) {
  drone->state = DRONE_STATE_IDLE;
  drone->sensor_data.altitude = 0.0f;
  drone->sensor_data.speed = 0.0f;
  drone->sensor_data.heading = 0.0f;
}

// Update the drone's state machine
void drone_update(struct drone *drone, struct drone_remote_control *remote_control) {
  switch (drone->state) {
    case DRONE_STATE_IDLE:
      if (remote_control->command == DRONE_COMMAND_TAKE_OFF) {
        drone->state = DRONE_STATE_TAKING_OFF;
      }
      break;
    case DRONE_STATE_TAKING_OFF:
      if (drone->sensor_data.altitude >= 10.0f) {
        drone->state = DRONE_STATE_HOVERING;
      }
      break;
    case DRONE_STATE_HOVERING:
      if (remote_control->command == DRONE_COMMAND_LAND) {
        drone->state = DRONE_STATE_LANDING;
      } else if (remote_control->command == DRONE_COMMAND_CRASH) {
        drone->state = DRONE_STATE_CRASHED;
      }
      break;
    case DRONE_STATE_LANDING:
      if (drone->sensor_data.altitude <= 0.0f) {
        drone->state = DRONE_STATE_IDLE;
      }
      break;
    case DRONE_STATE_CRASHED:
      // Do nothing
      break;
  }
}

// Print the drone's state
void drone_print_state(struct drone *drone) {
  switch (drone->state) {
    case DRONE_STATE_IDLE:
      printf("Drone is idle\n");
      break;
    case DRONE_STATE_TAKING_OFF:
      printf("Drone is taking off\n");
      break;
    case DRONE_STATE_HOVERING:
      printf("Drone is hovering\n");
      break;
    case DRONE_STATE_LANDING:
      printf("Drone is landing\n");
      break;
    case DRONE_STATE_CRASHED:
      printf("Drone has crashed\n");
      break;
  }
}

// Main function
int main() {
  // Create a new drone
  struct drone drone;
  drone_init(&drone);

  // Create a new drone remote control
  struct drone_remote_control remote_control;

  // Main loop
  while (1) {
    // Update the drone's state machine
    drone_update(&drone, &remote_control);

    // Print the drone's state
    drone_print_state(&drone);

    // Sleep for a bit
    sleep(1);
  }

  return 0;
}