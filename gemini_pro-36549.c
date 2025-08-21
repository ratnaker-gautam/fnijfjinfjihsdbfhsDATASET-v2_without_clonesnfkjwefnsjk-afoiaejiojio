//GEMINI-pro DATASET v1.0 Category: Drone Remote Control ; Style: Ada Lovelace
// Ada Lovelace's C Drone Remote Control

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the drone's state
typedef enum {
  DRONE_STATE_IDLE,
  DRONE_STATE_FLYING,
  DRONE_STATE_LANDING
} drone_state_t;

// Define the drone's commands
typedef enum {
  DRONE_COMMAND_TAKEOFF,
  DRONE_COMMAND_LAND,
  DRONE_COMMAND_FORWARD,
  DRONE_COMMAND_BACKWARD,
  DRONE_COMMAND_LEFT,
  DRONE_COMMAND_RIGHT,
  DRONE_COMMAND_UP,
  DRONE_COMMAND_DOWN
} drone_command_t;

// Define the drone's struct
typedef struct {
  drone_state_t state;
  int x;
  int y;
  int z;
} drone_t;

// Create a new drone
drone_t* drone_create() {
  drone_t* drone = malloc(sizeof(drone_t));
  if (drone == NULL) {
    return NULL;
  }

  drone->state = DRONE_STATE_IDLE;
  drone->x = 0;
  drone->y = 0;
  drone->z = 0;

  return drone;
}

// Destroy a drone
void drone_destroy(drone_t* drone) {
  if (drone == NULL) {
    return;
  }

  free(drone);
}

// Take off the drone
void drone_takeoff(drone_t* drone) {
  if (drone == NULL) {
    return;
  }

  if (drone->state != DRONE_STATE_IDLE) {
    return;
  }

  drone->state = DRONE_STATE_FLYING;
}

// Land the drone
void drone_land(drone_t* drone) {
  if (drone == NULL) {
    return;
  }

  if (drone->state != DRONE_STATE_FLYING) {
    return;
  }

  drone->state = DRONE_STATE_LANDING;
}

// Move the drone forward
void drone_forward(drone_t* drone) {
  if (drone == NULL) {
    return;
  }

  if (drone->state != DRONE_STATE_FLYING) {
    return;
  }

  drone->x++;
}

// Move the drone backward
void drone_backward(drone_t* drone) {
  if (drone == NULL) {
    return;
  }

  if (drone->state != DRONE_STATE_FLYING) {
    return;
  }

  drone->x--;
}

// Move the drone left
void drone_left(drone_t* drone) {
  if (drone == NULL) {
    return;
  }

  if (drone->state != DRONE_STATE_FLYING) {
    return;
  }

  drone->y--;
}

// Move the drone right
void drone_right(drone_t* drone) {
  if (drone == NULL) {
    return;
  }

  if (drone->state != DRONE_STATE_FLYING) {
    return;
  }

  drone->y++;
}

// Move the drone up
void drone_up(drone_t* drone) {
  if (drone == NULL) {
    return;
  }

  if (drone->state != DRONE_STATE_FLYING) {
    return;
  }

  drone->z++;
}

// Move the drone down
void drone_down(drone_t* drone) {
  if (drone == NULL) {
    return;
  }

  if (drone->state != DRONE_STATE_FLYING) {
    return;
  }

  drone->z--;
}

// Print the drone's state
void drone_print_state(drone_t* drone) {
  if (drone == NULL) {
    return;
  }

  printf("State: %s\n", drone->state == DRONE_STATE_IDLE ? "Idle" : drone->state == DRONE_STATE_FLYING ? "Flying" : "Landing");
  printf("Position: (%d, %d, %d)\n", drone->x, drone->y, drone->z);
}

// Main function
int main() {
  // Create a new drone
  drone_t* drone = drone_create();

  // Take off the drone
  drone_takeoff(drone);

  // Move the drone forward
  drone_forward(drone);

  // Move the drone up
  drone_up(drone);

  // Move the drone left
  drone_left(drone);

  // Move the drone backward
  drone_backward(drone);

  // Move the drone down
  drone_down(drone);

  // Land the drone
  drone_land(drone);

  // Print the drone's state
  drone_print_state(drone);

  // Destroy the drone
  drone_destroy(drone);

  return 0;
}